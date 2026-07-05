#pragma once

/**
 * AItemFood — Еда (консервы, тушёнка, рations).
 * Восстанавливает голод при использовании.
 */

#include "AItemBase.h"

API_CLASS()
class INEVITABILITY_API AItemFood : public AItemBase
{
    API_BODY()
public:
    AItemFood();

    // ── Свойства еды ──
    
    API_FIELD()
    float HungerRestoreAmount = 30.0f;

    API_FIELD()
    float HealthRestoreAmount = 0.0f;

    API_FIELD()
    String FoodType = TEXT("Консервы");

    // ── Методы ──
    
    void OnStartup() override;

    /// Использование еды
    void OnUse(APlayerCharacter* player) override;
};
