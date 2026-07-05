#include "ASurvivalComponent.h"
#include "Engine/World.h"
#include "Engine/Debug/DebugLog.h"

ASurvivalComponent::ASurvivalComponent()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ASurvivalComponent::OnStartup()
{
    Super::OnStartup();

    // Запуск таймера выживания (каждые 60 секунд)
    SurvivalTimer.Start(60.0f, true, [this]()
    {
        SurvivalTick();
    });

    Debug::Log("[ASurvivalComponent] Система выживания инициализирована");
}

void ASurvivalComponent::OnUpdate(float deltaTime)
{
    Super::OnUpdate(deltaTime);

    // Обновление таймера
    SurvivalTimer.Update(deltaTime);
}

void ASurvivalComponent::SurvivalTick()
{
    // Уменьшение голода и жажды
    Hunger = Math::Max(0.0f, Hunger - HungerDecayRate);
    Thirst = Math::Max(0.0f, Thirst - ThirstDecayRate);

    // Накопление холода (зависит от температуры окружающей среды)
    float tempDiff = EnvironmentTemperature - ComfortTemperature;
    if (tempDiff < 0)
    {
        Cold = Math::Min(100.0f, Cold + Math::Abs(tempDiff) * ColdAccumulationRate);
    }
    else
    {
        Cold = Math::Max(0.0f, Cold - tempDiff * ColdAccumulationRate * 0.5f);
    }

    // Урон от голода
    if (Hunger <= HungerDamageThreshold)
    {
        Health = Math::Max(0.0f, Health - HungerDamageRate);
        Debug::Log("[ASurvivalComponent] Голод наносит урон здоровью");
    }

    // Урон от холода
    if (Cold >= ColdDamageThreshold)
    {
        Health = Math::Max(0.0f, Health - ColdDamageRate);
        Debug::Log("[ASurvivalComponent] Холод наносит урон здоровью");
    }

    // Проверка смерти
    if (!IsAlive())
    {
        Debug::Log("[ASurvivalComponent] Вортаков погиб от истощения...");
    }

    // Логирование статуса
    Debug::Log(String::Format(TEXT("[Survival] HP:{:.0f} Hunger:{:.0f} Thirst:{:.0f} Cold:{:.0f}"),
        Health, Hunger, Thirst, Cold));
}

void ASurvivalComponent::Eat(float amount)
{
    Hunger = Math::Min(100.0f, Hunger + amount);
    Debug::Log(String::Format(TEXT("[ASurvivalComponent] Съел еду. Голод: {:.0f}"), Hunger));
}

void ASurvivalComponent::Drink(float amount)
{
    Thirst = Math::Min(100.0f, Thirst + amount);
    Debug::Log(String::Format(TEXT("[ASurvivalComponent] Выпил воды. Жажда: {:.0f}"), Thirst));
}

void ASurvivalComponent::WarmUp(float amount)
{
    Cold = Math::Max(0.0f, Cold - amount);
    Debug::Log(String::Format(TEXT("[ASurvivalComponent] Согрелся. Холод: {:.0f}"), Cold));
}

void ASurvivalComponent::Rest(float amount)
{
    Fatigue = Math::Max(0.0f, Fatigue - amount);
    Debug::Log(String::Format(TEXT("[ASurvivalComponent] Отдохнул. Усталость: {:.0f}"), Fatigue));
}

String ASurvivalComponent::GetStatusText() const
{
    return String::Format(TEXT("HP:{:.0f} Hunger:{:.0f} Thirst:{:.0f} Cold:{:.0f} Fatigue:{:.0f}"),
        Health, Hunger, Thirst, Cold, Fatigue);
}
