#pragma once

/**
 * UQuestManager — Менеджер квестов.
 * Управляет прогрессией сюжета и отслеживанием квестов.
 */

#include "Engine/Script.h"
#include "Engine/Collections/Array.h"
#include "Engine/Serialization/BitStream.h"
#include "Engine/Debug/DebugLog.h"

// Состояние квеста
API_ENUM()
enum class QuestState
{
    Locked,     // Ещё не доступен
    Active,     // Активен
    Completed,  // Завершён
    Failed      // Провален
};

// Данные квеста
API_STRUCT()
struct QuestData
{
    API_FIELD()
    String ID;

    API_FIELD()
    String Title;

    API_FIELD()
    String Description;

    API_FIELD()
    QuestState State = QuestState::Locked;

    API_FIELD()
    Array<String> Objectives;

    API_FIELD()
    Array<String> CompletedObjectives;
};

API_CLASS()
class INEVITABILITY_API UQuestManager : public Script
{
    API_BODY()
public:
    UQuestManager();

    // ── Квесты ──
    
    API_FIELD()
    Array<QuestData> Quests;

    // ── Методы ──
    
    void OnStartup() override;
    void OnUpdate(float deltaTime) override;

    /// Инициализация всех квестов
    void InitializeQuests();

    /// Активация квеста
    void ActivateQuest(const String& questID);

    /// Завершение квеста
    void CompleteQuest(const String& questID);

    /// Провал квеста
    void FailQuest(const String& questID);

    /// Проверка, завершён ли квест
    bool IsQuestCompleted(const String& questID) const;

    /// Проверка, активен ли квест
    bool IsQuestActive(const String& questID) const;

    /// Получение данных квеста
    const QuestData* GetQuest(const String& questID) const;

    /// Выполнение цели квеста
    void CompleteObjective(const String& questID, const String& objectiveID);

    /// Получение списка активных квестов
    Array<QuestData> GetActiveQuests() const;

    /// Сохранение состояния
    void Serialize(BitStream* stream) const;

    /// Загрузка состояния
    void Deserialize(BitStream* stream);
};
