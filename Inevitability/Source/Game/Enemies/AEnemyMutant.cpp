#include "AEnemyMutant.h"
#include "../Player/APlayerCharacter.h"
#include "Engine/World.h"
#include "Engine/Level.h"
#include "Engine/Physics/Physics.h"
#include "Engine/Physics/PhysicsQuery.h"
#include "Engine/Colliders/CapsuleCollider.h"
#include "Engine/Debug/DebugLog.h"
#include "Engine/Math/Math.h"

AEnemyMutant::AEnemyMutant()
{
    PrimaryActorTick.bCanEverTick = true;

    // Настройка коллизии
    CapsuleCollider->SetCapsuleHalfHeight(88.0f);
    CapsuleCollider->SetCapsuleRadius(34.0f);

    // Скорость движения
    GetCharacterMovement()->SetMaxWalkSpeed(PatrolSpeed);

    // Настройка AI
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void AEnemyMutant::OnStartup()
{
    Super::OnStartup();

    SpawnPosition = GetActorPosition();

    // Таймер патрулирования
    PatrolTimer.Start(3.0f, true, [this]()
    {
        if (CurrentState == EnemyAIState::Patrol)
        {
            // Выбор новой точки патрулирования
            float angle = Math::Rand() * PI2;
            float radius = Math::Rand() * PatrolRadius;
            PatrolTarget = SpawnPosition + Vector3(
                Math::Cos(angle) * radius,
                Math::Sin(angle) * radius,
                0
            );
        }
    });

    Debug::Log("[AEnemyMutant] Мутант создан");
}

void AEnemyMutant::OnUpdate(float deltaTime)
{
    Super::OnUpdate(deltaTime);

    PatrolTimer.Update(deltaTime);

    // State machine
    switch (CurrentState)
    {
    case EnemyAIState::Patrol:
        Patrol(deltaTime);
        if (CanSeePlayer())
        {
            CurrentState = EnemyAIState::Chase;
            GetCharacterMovement()->SetMaxWalkSpeed(ChaseSpeed);
            Debug::Log("[AEnemyMutant] Обнаружен игрок! Преследование.");
        }
        break;

    case EnemyAIState::Chase:
        Chase(deltaTime);
        if (!CanSeePlayer())
        {
            CurrentState = EnemyAIState::Return;
            GetCharacterMovement()->SetMaxWalkSpeed(PatrolSpeed);
            Debug::Log("[AEnemyMutant] Игрок потерян. Возврат.");
        }
        else if (GetDistanceToPlayer() < AttackRange)
        {
            CurrentState = EnemyAIState::Attack;
            Debug::Log("[AEnemyMutant] Атака!");
        }
        break;

    case EnemyAIState::Attack:
        Attack();
        if (GetDistanceToPlayer() > AttackRange * 1.5f)
        {
            CurrentState = EnemyAIState::Chase;
            Debug::Log("[AEnemyMutant] Догоняю!");
        }
        break;

    case EnemyAIState::Return:
        ReturnToSpawn(deltaTime);
        if (Vector3::Distance(GetActorPosition(), SpawnPosition) < 50.0f)
        {
            CurrentState = EnemyAIState::Patrol;
            Debug::Log("[AEnemyMutant] Вернулся к спавну.");
        }
        else if (CanSeePlayer())
        {
            CurrentState = EnemyAIState::Chase;
            GetCharacterMovement()->SetMaxWalkSpeed(ChaseSpeed);
            Debug::Log("[AEnemyMutant] Снова вижу игрока!");
        }
        break;
    }
}

void AEnemyMutant::Patrol(float deltaTime)
{
    // Движение к цели патрулирования
    Vector3 direction = (PatrolTarget - GetActorPosition()).Normalized();
    direction.Z = 0;

    GetCharacterMovement()->AddInputVector(direction * PatrolSpeed);

    // Поворот в сторону движения
    if (direction.Length() > 0.1f)
    {
        float yaw = Math::Atan2(direction.Y, direction.X) * Rad2Deg;
        SetActorRotation(Quaternion::Euler(0, yaw, 0));
    }
}

void AEnemyMutant::Chase(float deltaTime)
{
    // Поиск игрока
    APlayerCharacter* player = Cast<APlayerCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn());
    if (!player) return;

    // Движение к игроку
    Vector3 direction = (player->GetActorPosition() - GetActorPosition()).Normalized();
    direction.Z = 0;

    GetCharacterMovement()->AddInputVector(direction * ChaseSpeed);

    // Поворот к игроку
    float yaw = Math::Atan2(direction.Y, direction.X) * Rad2Deg;
    SetActorRotation(Quaternion::Euler(0, yaw, 0));
}

void AEnemyMutant::Attack()
{
    // Проверка кулдауна
    float currentTime = GetWorld()->GetTime();
    if (currentTime - LastAttackTime < AttackCooldown)
    {
        return;
    }

    LastAttackTime = currentTime;

    // Поиск игрока
    APlayerCharacter* player = Cast<APlayerCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn());
    if (!player) return;

    // Проверка расстояния
    if (GetDistanceToPlayer() > AttackRange * 1.2f)
    {
        return;
    }

    // Нанесение урона
    player->TakeDamage(Damage);

    Debug::Log(String::Format(TEXT("[AEnemyMutant] Атака! Урон: {:.0f}"), Damage));
}

void AEnemyMutant::ReturnToSpawn(float deltaTime)
{
    Vector3 direction = (SpawnPosition - GetActorPosition()).Normalized();
    direction.Z = 0;

    GetCharacterMovement()->AddInputVector(direction * PatrolSpeed);
}

void AEnemyMutant::TakeDamage(float amount)
{
    Health = Math::Max(0.0f, Health - amount);

    Debug::Log(String::Format(TEXT("[AEnemyMutant] Получил урон: {:.0f}. HP: {:.0f}"), amount, Health));

    if (Health <= 0)
    {
        Die();
    }
}

bool AEnemyMutant::CanSeePlayer() const
{
    APlayerCharacter* player = Cast<APlayerCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn());
    if (!player) return false;

    float distance = GetDistanceToPlayer();
    if (distance > SightRange) return false;

    // Проверка Line of Sight
    Vector3 start = GetActorPosition() + Vector3(0, 0, 64.0f);
    Vector3 end = player->GetActorPosition() + Vector3(0, 0, 64.0f);

    RayCastHit hit;
    if (Physics::RayCast(start, end, hit, Layers::Default))
    {
        return hit.GetActor() == player;
    }

    return false;
}

float AEnemyMutant::GetDistanceToPlayer() const
{
    APlayerCharacter* player = Cast<APlayerCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn());
    if (!player) return FLT_MAX;

    return Vector3::Distance(GetActorPosition(), player->GetActorPosition());
}

void AEnemyMutant::Die()
{
    Debug::Log("[AEnemyMutant] Мутант уничтожен!");

    // Анимация смерти (в реальном проекте)
    // Destroy();
}
