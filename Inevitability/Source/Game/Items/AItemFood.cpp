#include "AItemFood.h"
#include "../Player/APlayerCharacter.h"
#include "../Player/ASurvivalComponent.h"
#include "Engine/Debug/DebugLog.h"

AItemFood::AItemFood()
{
    ItemType = ItemType::Food;
    ItemName = TEXT("Консервы");
    Description = TEXT("Банка консервированного мяса. Восстанавливает голод.");
    ItemColor = Color(0.6f, 0.3f, 0.1f); // Коричневый
}

void AItemFood::OnStartup()
{
    Super::OnStartup();

    Debug::Log(String::Format(TEXT("[AItemFood] Создана еда: {}"), FoodType));
}

void AItemFood::OnUse(APlayerCharacter* player)
{
    if (!player || !player->SurvivalComponent) return;

    // Восстановление голода
    player->SurvivalComponent->Eat(HungerRestoreAmount);

    // Восстановление здоровья (если есть)
    if (HealthRestoreAmount > 0)
    {
        player->SurvivalComponent->Health = Math::Min(100.0f,
            player->SurvivalComponent->Health + HealthRestoreAmount);
    }

    Debug::Log(String::Format(TEXT("[AItemFood] {} съеден. Голод: {:.0f}"),
        FoodType, player->SurvivalComponent->Hunger));

    // Удаление предмета из инвентаря
    Destroy();
}
