#pragma once

/**
 * AItemWeapon — Оружие (нож, топор, палка).
 * Используется для обороны от мутантов.
 */

#include "AItemBase.h"

API_CLASS()
class INEVITABILITY_API AItemWeapon : public AItemBase
{
    API_BODY()
public:
    AItemWeapon();

    // ── Свойства оружия ──
    
    API_FIELD()
    float Damage = 15.0f;

    API_FIELD()
    float AttackRange = 100.0f;

    API_FIELD()
    float AttackCooldown = 1.0f;

    API_FIELD()
    String WeaponType = TEXT("Нож");

    // ── Методы ──
    
    void OnStartup() override;

    /// Атака оружием
    void Attack(APlayerCharacter* player);

    /// Использование оружия
    void OnUse(APlayerCharacter* player) override;

private:
    float LastAttackTime = 0.0f;
};
