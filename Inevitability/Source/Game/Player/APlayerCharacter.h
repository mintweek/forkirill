#pragma once

/**
 * APlayerCharacter — Главный герой Вортаков.
 * Лесник, очнувшийся в болоте через 237 лет.
 * Первое лицо, выживание, исследование мира.
 */

#include "Engine/Character.h"
#include "Engine/Input.h"
#include "Engine/Serialization/BitStream.h"
#include "Engine/Content/Asset.h"
#include "Engine/Physics/PhysicsQuery.h"
#include "Engine/Audio/AudioSource.h"
#include "Engine/Level.h"
#include "Engine/Timer.h"
#include "Engine/Collections/Array.h"
#include "Engine/Math/Vector3.h"
#include "Engine/Math/Math.h"

// Компонент выживания (объявлен в отдельном файле)
class ASurvivalComponent;

API_CLASS()
class INEVITABILITY_API APlayerCharacter : public Character
{
    API_BODY()
public:
    APlayerCharacter();

    // ── Компоненты ──
    API_FIELD()
    ASurvivalComponent* SurvivalComponent = nullptr;

    API_FIELD()
    Camera* PlayerCamera = nullptr;

    API_FIELD()
    AudioSource* FootstepAudio = nullptr;

    // ── Параметры движения ──
    API_FIELD()
    float WalkSpeed = 150.0f;

    API_FIELD()
    float SprintSpeed = 300.0f;

    API_FIELD()
    float LookSensitivity = 0.3f;

    API_FIELD()
    float InteractionRange = 200.0f;

    // ── Состояние ──
    API_FIELD()
    bool bIsSprinting = false;

    API_FIELD()
    bool bIsInteracting = false;

    API_FIELD()
    float CurrentPitch = 0.0f;

    // ── Методы ──
    
    /// Инициализация персонажа
    void OnStartup() override;

    /// Обновление каждый кадр
    void OnUpdate(float deltaTime) override;

    /// Обработка ввода
    void OnInputAction(InputAction action, float value);

    /// Обработка движения мыши
    void OnMousePosition(float2 delta);

    /// Взаимодействие с объектом (клавиша E)
    void Interact();

    /// Получение урона
    void TakeDamage(float amount);

    /// Лечение
    void Heal(float amount);

    /// Проверка видимости объекта
    bool CanSeeActor(Actor* target, float maxDistance) const;

    /// Получение направления взгляда
    Vector3 GetLookDirection() const;

    /// Сохранение состояния
    void Serialize(BitStream* stream) const override;

    /// Загрузка состояния
    void Deserialize(BitStream* stream) override;

private:
    /// Обработка движения
    void HandleMovement(float deltaTime);

    /// Обработка обзора
    void HandleLook(float deltaTime);

    /// Воспроизведение звука шага
    void PlayFootstep();

    Timer FootstepTimer;
    float YawRotation = 0.0f;
};
