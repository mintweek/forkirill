#include "APlayerCharacter.h"
#include "ASurvivalComponent.h"
#include "Engine/World.h"
#include "Engine/Level.h"
#include "Engine/Input.h"
#include "Engine/Camera/Camera.h"
#include "Engine/Audio/AudioSource.h"
#include "Engine/Physics/Physics.h"
#include "Engine/Physics/PhysicsQuery.h"
#include "Engine/Collections/Array.h"
#include "Engine/Math/Math.h"
#include "Engine/Debug/DebugLog.h"
#include "Engine/Content/Content.h"
#include "Engine/TimerManager.h"

APlayerCharacter::APlayerCharacter()
{
    // Настройка персонажа по умолчанию
    PrimaryActorTick.bCanEverTick = true;
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    // Капсула коллизии
    CapsuleComponent->SetCapsuleHalfHeight(96.0f);
    CapsuleComponent->SetCapsuleRadius(34.0f);

    // Скелетная mesh (заглушка — low-poly модель с капюшоном/плащом)
    // В реальном проекте: Content/Meshes/SK_PlayerCharacter

    // Камера от первого лица
    PlayerCamera = CreateChild<Camera>(TEXT("PlayerCamera"));
    PlayerCamera->SetRelativePosition(Vector3(0, 0, 64.0f));
    PlayerCamera->SetFarPlane(10000.0f);
    PlayerCamera->SetFieldOfView(70.0f);
    PlayerCamera->SetParent(this);

    // Компонент выживания
    SurvivalComponent = CreateChild<ASurvivalComponent>(TEXT("Survival"));
    SurvivalComponent->SetParent(this);

    // Аудио шагов
    FootstepAudio = CreateChild<AudioSource>(TEXT("FootstepAudio"));
    FootstepAudio->SetRelativePosition(Vector3(0, 0, 0));
    FootstepAudio->SetLooping(false);
    FootstepAudio->SetVolume(0.5f);
    FootstepAudio->SetParent(this);

    // Настройка физики
    GetCharacterMovement()->SetMaxWalkSpeed(WalkSpeed);
    GetCharacterMovement()->SetGravityScale(1.0f);
    GetCharacterMovement()->SetAirControl(0.2f);

    // Привязка ввода
    InputAction& moveForward = Input::BindAction(this, &APlayerCharacter::OnInputAction);
    moveForward.BindKey(KeyboardKeys::W);
    moveForward.BindKey(KeyboardKeys::S);
    moveForward.BindKey(KeyboardKeys::A);
    moveForward.BindKey(KeyboardKeys::D);
    moveForward.BindKey(KeyboardKeys::Space);
    moveForward.BindKey(KeyboardKeys::LeftShift);
    moveForward.BindKey(KeyboardKeys::E);
    moveForward.BindKey(KeyboardKeys::I);
    moveForward.BindKey(KeyboardKeys::Tab);

    // Привязка мыши
    Input::BindMousePosition(this, &APlayerCharacter::OnMousePosition);
}

void APlayerCharacter::OnStartup()
{
    Super::OnStartup();

    // Запуск таймера шагов
    FootstepTimer.Start(0.5f, true, [this]()
    {
        PlayFootstep();
    });

    Debug::Log("[APlayerCharacter] Вортаков очнулся в болоте...");
}

void APlayerCharacter::OnUpdate(float deltaTime)
{
    Super::OnUpdate(deltaTime);

    HandleMovement(deltaTime);
    HandleLook(deltaTime);

    // Обновление позиции камеры (плавное покачивание при ходьбе)
    if (GetVelocity().Length() > 10.0f)
    {
        float bobAmount = Math::Sin(GetWorld()->GetTime() * 8.0f) * 3.0f;
        PlayerCamera->SetRelativePosition(Vector3(0, 0, 64.0f + bobAmount));
    }
    else
    {
        PlayerCamera->SetRelativePosition(Vector3(0, 0, 64.0f));
    }

    // Обновление таймера шагов
    if (GetVelocity().Length() > 10.0f)
    {
        FootstepTimer.SetRate(bIsSprinting ? 0.3f : 0.5f);
    }
    else
    {
        FootstepTimer.Stop();
    }
}

void APlayerCharacter::OnInputAction(InputAction action, float value)
{
    KeyboardKeys key = action.Key;

    switch (key)
    {
    case KeyboardKeys::LeftShift:
        bIsSprinting = (value > 0.5f);
        GetCharacterMovement()->SetMaxWalkSpeed(bIsSprinting ? SprintSpeed : WalkSpeed);
        break;

    case KeyboardKeys::E:
        if (value > 0.5f)
            Interact();
        break;

    case KeyboardKeys::I:
        // Открытие инвентаря (обрабатывается в UI)
        break;

    case KeyboardKeys::Tab:
        // Открытие карты (обрабатывается в UI)
        break;

    default:
        break;
    }
}

void APlayerCharacter::OnMousePosition(float2 delta)
{
    // Горизонтальный поворот (Yaw)
    YawRotation += delta.X * LookSensitivity;
    
    // Вертикальный наклон (Pitch) с ограничением
    CurrentPitch -= delta.Y * LookSensitivity;
    CurrentPitch = Math::Clamp(CurrentPitch, -80.0f, 80.0f);

    // Применение поворота
    SetActorRotation(Quaternion::Euler(0, YawRotation, 0));
    PlayerCamera->SetRelativeRotation(Quaternion::Euler(CurrentPitch, 0, 0));
}

void APlayerCharacter::Interact()
{
    // Raycast от камеры вперёд
    Vector3 start = PlayerCamera->GetWorldPosition();
    Vector3 end = start + GetLookDirection() * InteractionRange;

    RayCastHit hit;
    if (Physics::RayCast(start, end, hit, Layers::Default))
    {
        Actor* hitActor = hit.GetActor();
        if (hitActor)
        {
            Debug::Log(String::Format(TEXT("[Interact] Взаимодействие с: {}"), hitActor->GetName()));

            // Вызов виртуального метода взаимодействия
            // (каждый предмет переопределяет свой вариант)
        }
    }
}

void APlayerCharacter::TakeDamage(float amount)
{
    if (SurvivalComponent)
    {
        SurvivalComponent->Health = Math::Max(0.0f, SurvivalComponent->Health - amount);
        
        if (SurvivalComponent->Health <= 0.0f)
        {
            Debug::Log("[APlayerCharacter] Вортаков погиб...");
            // Обработка смерти
        }
    }
}

void APlayerCharacter::Heal(float amount)
{
    if (SurvivalComponent)
    {
        SurvivalComponent->Health = Math::Min(100.0f, SurvivalComponent->Health + amount);
    }
}

bool APlayerCharacter::CanSeeActor(Actor* target, float maxDistance) const
{
    if (!target) return false;

    Vector3 myPos = GetActorPosition();
    Vector3 targetPos = target->GetActorPosition();
    float distance = Vector3::Distance(myPos, targetPos);

    if (distance > maxDistance) return false;

    // Проверка Line of Sight
    RayCastHit hit;
    Vector3 direction = (targetPos - myPos).Normalized();
    Vector3 end = myPos + direction * maxDistance;

    if (Physics::RayCast(myPos, end, hit, Layers::Default))
    {
        return hit.GetActor() == target;
    }

    return true;
}

Vector3 APlayerCharacter::GetLookDirection() const
{
    return PlayerCamera->GetForward();
}

void APlayerCharacter::HandleMovement(float deltaTime)
{
    // Получение вектора ввода
    float forward = 0.0f;
    float right = 0.0f;

    if (Input::GetKey(KeyboardKeys::W)) forward += 1.0f;
    if (Input::GetKey(KeyboardKeys::S)) forward -= 1.0f;
    if (Input::GetKey(KeyboardKeys::D)) right += 1.0f;
    if (Input::GetKey(KeyboardKeys::A)) right -= 1.0f;

    // Нормализация
    float length = Math::Sqrt(forward * forward + right * right);
    if (length > 0.0f)
    {
        forward /= length;
        right /= length;
    }

    // Преобразование в мировые координаты
    Vector3 forwardDir = GetActorForward();
    Vector3 rightDir = GetActorRight();

    Vector3 movement = (forwardDir * forward + rightDir * right) * GetCharacterMovement()->GetMaxWalkSpeed();
    movement.Z = 0; // Только горизонтальное движение

    GetCharacterMovement()->AddInputVector(movement);
}

void APlayerCharacter::HandleLook(float deltaTime)
{
    // Обзор уже обрабатывается в OnMousePosition
}

void APlayerCharacter::PlayFootstep()
{
    if (GetVelocity().Length() > 10.0f && FootstepAudio)
    {
        // В реальном проекте: загрузка звука из ассетов
        // FootstepAudio->SetClip(Content::Load<AudioClip>(L"Content/Audio/S_Footstep"));
        FootstepAudio->Play();
    }
}

void APlayerCharacter::Serialize(BitStream* stream) const
{
    Super::Serialize(stream);
    stream->WriteFloat(GetActorPosition().X);
    stream->WriteFloat(GetActorPosition().Y);
    stream->WriteFloat(GetActorPosition().Z);
    stream->WriteFloat(YawRotation);
    stream->WriteFloat(CurrentPitch);
    if (SurvivalComponent)
    {
        stream->WriteFloat(SurvivalComponent->Health);
        stream->WriteFloat(SurvivalComponent->Hunger);
        stream->WriteFloat(SurvivalComponent->Thirst);
    }
}

void APlayerCharacter::Deserialize(BitStream* stream)
{
    Super::Deserialize(stream);
    float x = stream->ReadFloat();
    float y = stream->ReadFloat();
    float z = stream->ReadFloat();
    SetActorPosition(Vector3(x, y, z));
    YawRotation = stream->ReadFloat();
    CurrentPitch = stream->ReadFloat();
    SetActorRotation(Quaternion::Euler(0, YawRotation, 0));
    if (SurvivalComponent)
    {
        SurvivalComponent->Health = stream->ReadFloat();
        SurvivalComponent->Hunger = stream->ReadFloat();
        SurvivalComponent->Thirst = stream->ReadFloat();
    }
}
