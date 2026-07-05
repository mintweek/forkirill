#include "AItemWeapon.h"
#include "../Player/APlayerCharacter.h"
#include "Engine/World.h"
#include "Engine/Physics/Physics.h"
#include "Engine/Physics/PhysicsQuery.h"
#include "Engine/Debug/DebugLog.h"

AItemWeapon::AItemWeapon()
{
    ItemType = ItemType::Knife;
    ItemName = TEXT("Нож");
    Description = TEXT("Ржавый нож. Можно использовать для защиты.");
    ItemColor = Color(0.7f, 0.7f, 0.7f); // Серый
    bIsQuestItem = false;
}

void AItemWeapon::OnStartup()
{
    Super::OnStartup();

    Debug::Log(String::Format(TEXT("[AItemWeapon] Создано оружие: {}"), WeaponType));
}

void AItemWeapon::Attack(APlayerCharacter* player)
{
    if (!player) return;

    // Проверка кулдауна
    float currentTime = GetWorld()->GetTime();
    if (currentTime - LastAttackTime < AttackCooldown)
    {
        return;
    }

    LastAttackTime = currentTime;

    // Raycast от камеры
    Vector3 start = player->GetActorPosition() + Vector3(0, 0, 64.0f);
    Vector3 end = start + player->GetLookDirection() * AttackRange;

    RayCastHit hit;
    if (Physics::RayCast(start, end, hit, Layers::Default))
    {
        Actor* hitActor = hit.GetActor();
        if (hitActor && hitActor->GetClass()->IsChildOf<ACharacter>())
        {
            // Попадание по врагу
            Debug::Log(String::Format(TEXT("[AItemWeapon] {} нанёс урон: {:.0f}"), WeaponType, Damage));

            // Нанесение урона врагу
            // (в реальном проекте: вызов методаTakeDamage у врага)
        }
    }

    Debug::Log(String::Format(TEXT("[AItemWeapon] {} атаковал"), WeaponType));
}

void AItemWeapon::OnUse(APlayerCharacter* player)
{
    Attack(player);
}
