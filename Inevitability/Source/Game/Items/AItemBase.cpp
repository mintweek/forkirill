#include "AItemBase.h"
#include "Engine/World.h"
#include "Engine/Colliders/BoxCollider.h"
#include "Engine/Debug/DebugLog.h"
#include "Engine/Math/Math.h"
#include "Engine/Input.h"

AItemBase::AItemBase()
{
    PrimaryActorTick.bCanEverTick = true;

    // Создание коллизии для подбора
    PickupCollider = CreateDefaultSubobject<BoxCollider>(TEXT("PickupCollider"));
    PickupCollider->SetBoxExtent(Vector3(30.0f, 30.0f, 30.0f));
    PickupCollider->SetCollisionEnabled(CollisionEnabledType::QueryOnly);
    PickupCollider->SetCollisionResponseToAllChannels(ECR_Overlap);
    PickupCollider->SetGenerateOverlapEvents(true);
    RootComponent = PickupCollider;

    // Mesh по умолчанию (будет заменён в наследниках)
    // В реальном проекте: загрузка из ассетов
}

void AItemBase::OnStartup()
{
    Super::OnStartup();

    BasePosition = GetActorPosition();

    // Настройка коллизии
    PickupCollider->OnComponentBeginOverlap.AddDynamic(this, &AItemBase::OnPickupOverlap);

    Debug::Log(String::Format(TEXT("[AItemBase] Предмет создан: {}"), ItemName));
}

void AItemBase::OnUpdate(float deltaTime)
{
    Super::OnUpdate(deltaTime);

    HandleHoverAnimation(deltaTime);
}

void AItemBase::HandleHoverAnimation(float deltaTime)
{
    // Плавное парение над землёй
    HoverTimer += deltaTime * HoverSpeed;
    float hoverOffset = Math::Sin(HoverTimer) * HoverAmplitude;

    Vector3 currentPos = GetActorPosition();
    currentPos.Z = BasePosition.Z + hoverOffset;
    SetActorPosition(currentPos);

    // Медленное вращение
    Quaternion currentRot = GetActorRotation();
    Quaternion spin = Quaternion::Euler(0, deltaTime * 30.0f, 0);
    SetActorRotation(currentRot * spin);
}

void AItemBase::OnInteract(APlayerCharacter* player)
{
    if (!player) return;

    Debug::Log(String::Format(TEXT("[AItemBase] Взаимодействие с: {}"), ItemName));

    // Подбор предмета
    OnPickup(player);
}

void AItemBase::OnPickup(APlayerCharacter* player)
{
    if (!player) return;

    Debug::Log(String::Format(TEXT("[AItemBase] Подобран: {}"), ItemName));

    // Уведомление инвентаря
    // (в реальном проекте: вызов метода InventoryComponent->AddItem(this))

    // Удаление из мира
    Destroy();
}

void AItemBase::OnUse(APlayerCharacter* player)
{
    if (!player) return;

    Debug::Log(String::Format(TEXT("[AItemBase] Использован: {}"), ItemName));

    // Базовая реализация — ничего
    // Переопределяется в наследниках
}

String AItemBase::GetInfoText() const
{
    return String::Format(TEXT("{}\n{}"), ItemName, Description);
}
