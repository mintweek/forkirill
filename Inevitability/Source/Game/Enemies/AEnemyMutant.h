#pragma once

/**
 * AEnemyMutant — Враг-мутант.
 * Искажённый человек, бледно-зелёный, без глаз.
 * AI: Patrol → Chase → Attack
 */

#include "Engine/Character.h"
#include "Engine/Input.h"
#include "Engine/Serialization/BitStream.h"
#include "Engine/Debug/DebugLog.h"
#include "Engine/Timer.h"

// Состояние AI
API_ENUM()
enum class EnemyAIState
{
    Patrol,
    Chase,
    Attack,
    Return
};

API_CLASS()
class INEVITABILITY_API AEnemyMutant : public Character
{
    API_BODY()
public:
    AEnemyMutant();

    // ── Свойства врага ──
    
    API_FIELD()
    float Health = 100.0f;

    API_FIELD()
    float MaxHealth = 100.0f;

    API_FIELD()
    float Damage = 15.0f;

    API_FIELD()
    float AttackCooldown = 2.0f;

    API_FIELD()
    float PatrolRadius = 200.0f;

    API_FIELD()
    float ChaseSpeed = 250.0f;

    API_FIELD()
    float PatrolSpeed = 100.0f;

    API_FIELD()
    float SightRange = 1500.0f;

    API_FIELD()
    float AttackRange = 150.0f;

    // ── Состояние ──
    
    API_FIELD()
    EnemyAIState CurrentState = EnemyAIState::Patrol;

    // ── Методы ──
    
    void OnStartup() override;
    void OnUpdate(float deltaTime) override;

    /// Получение урона
    void TakeDamage(float amount);

    /// Проверка видимости игрока
    bool CanSeePlayer() const;

    /// Проверка расстояния до игрока
    float GetDistanceToPlayer() const;

    /// Патрулирование
    void Patrol(float deltaTime);

    /// Преследование
    void Chase(float deltaTime);

    /// Атака
    void Attack();

    /// Возврат к точке спавна
    void ReturnToSpawn(float deltaTime);

    /// Смерть
    void Die();

private:
    Vector3 SpawnPosition;
    Vector3 PatrolTarget;
    float LastAttackTime = 0.0f;
    Timer PatrolTimer;
};
