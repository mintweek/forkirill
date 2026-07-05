#pragma once

/**
 * AItemBase — Базовый класс для всех предметов в мире.
 * Предметы размещаются на земле и подбираются игроком.
 */

#include "Engine/Actor.h"
#include "Engine/Serialization/BitStream.h"
#include "Engine/Colliders/BoxCollider.h"
#include "Engine/Physics/Physics.h"
#include "Engine/Debug/DebugLog.h"
#include "Engine/Content/Asset.h"
#include "Engine/Material.h"

// Тип предмета
API_ENUM()
enum class ItemType
{
    Food,       // Еда (консервы, тушёнка)
    Water,      // Вода (фляга)
    Wood,       // Дерево (для костра)
    Scrap,      // Металлолом
    Note,       // Записка с лором
    Battery,    // Батарея
    Knife,      // Нож
    Medicine,   // Лекарство
    Cloth,      // Ткань (для бинта)
    Ammo,       // Боеприпасы
    Tool,       // Инструмент
    Quest       // Квестовый предмет
};

API_CLASS()
class INEVITABILITY_API AItemBase : public Actor
{
    API_BODY()
public:
    AItemBase();

    // ── Свойства предмета ──
    
    API_FIELD()
    ItemType ItemType = ItemType::Scrap;

    API_FIELD()
    String ItemName = TEXT("Предмет");

    API_FIELD()
    String Description = TEXT("Описание предмета");

    API_FIELD()
    int32 StackSize = 1;

    API_FIELD()
    bool bIsQuestItem = false;

    API_FIELD()
    String QuestID = TEXT("");

    // ── Визуал ──
    
    API_FIELD()
    StaticMesh* ItemMesh = nullptr;

    API_FIELD()
    MaterialInstance* ItemMaterial = nullptr;

    API_FIELD()
    Color ItemColor = Color::White;

    // ── Физика ──
    
    API_FIELD()
    BoxCollider* PickupCollider = nullptr;

    // ── Методы ──
    
    /// Инициализация
    void OnStartup() override;

    /// Обновление
    void OnUpdate(float deltaTime) override;

    /// Взаимодействие с предметом (вызывается при нажатии E)
    virtual void OnInteract(class APlayerCharacter* player);

    /// Подбор предмета
    virtual void OnPickup(class APlayerCharacter* player);

    /// Использование предмета
    virtual void OnUse(class APlayerCharacter* player);

    /// Получение информации о предмете
    String GetInfoText() const;

protected:
    /// Анимация парения над землёй
    void HandleHoverAnimation(float deltaTime);

    float HoverTimer = 0.0f;
    float HoverAmplitude = 5.0f;
    float HoverSpeed = 2.0f;
    Vector3 BasePosition;
};
