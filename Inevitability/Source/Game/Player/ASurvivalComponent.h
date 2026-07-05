#pragma once

/**
 * ASurvivalComponent — Система выживания (как в The Long Dark).
 * Здоровье, голод, жажда, холод, усталость.
 * Тик каждые 60 секунд реального времени.
 */

#include "Engine/Script.h"
#include "Engine/Serialization/BitStream.h"
#include "Engine/Timer.h"
#include "Engine/Debug/DebugLog.h"

API_CLASS()
class INEVITABILITY_API ASurvivalComponent : public Script
{
    API_BODY()
public:
    ASurvivalComponent();

    // ── Параметры выживания ──
    
    API_FIELD()
    float Health = 100.0f;

    API_FIELD()
    float Hunger = 100.0f;

    API_FIELD()
    float Thirst = 100.0f;

    API_FIELD()
    float Cold = 0.0f;

    API_FIELD()
    float Fatigue = 0.0f;

    // ── Константы тика ──
    
    API_FIELD()
    float HungerDecayRate = 0.5f;

    API_FIELD()
    float ThirstDecayRate = 0.8f;

    API_FIELD()
    float ColdAccumulationRate = 0.1f;

    API_FIELD()
    float FatigueAccumulationRate = 0.3f;

    // ── Пороги урона ──
    
    API_FIELD()
    float HungerDamageThreshold = 0.0f;

    API_FIELD()
    float ColdDamageThreshold = 80.0f;

    API_FIELD()
    float HungerDamageRate = 0.1f;

    API_FIELD()
    float ColdDamageRate = 0.2f;

    // ── Температура окружающей среды ──
    
    API_FIELD()
    float EnvironmentTemperature = -5.0f;

    API_FIELD()
    float ComfortTemperature = 15.0f;

    // ── Методы ──
    
    /// Инициализация
    void OnStartup() override;

    /// Обновление
    void OnUpdate(float deltaTime) override;

    /// Тик выживания (каждые 60 секунд)
    void SurvivalTick();

    /// Еда (восстанавливает голод)
    void Eat(float amount);

    /// Вода (восстанавливает жажду)
    void Drink(float amount);

    /// Согрев (снижает холод)
    void WarmUp(float amount);

    /// Отдых (снижает усталость)
    void Rest(float amount);

    /// Проверка, жив ли персонаж
    bool IsAlive() const { return Health > 0.0f; }

    /// Получение текстового статуса
    String GetStatusText() const;

private:
    Timer SurvivalTimer;
};
