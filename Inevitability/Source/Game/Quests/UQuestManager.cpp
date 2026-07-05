#include "UQuestManager.h"
#include "Engine/Debug/DebugLog.h"

UQuestManager::UQuestManager()
{
    PrimaryActorTick.bCanEverTick = true;
}

void UQuestManager::OnStartup()
{
    Super::OnStartup();
    InitializeQuests();
    Debug::Log("[UQuestManager] Менеджер квестов инициализирован");
}

void UQuestManager::OnUpdate(float deltaTime)
{
    Super::OnUpdate(deltaTime);
}

void UQuestManager::InitializeQuests()
{
    Quests.Clear();

    // Квест 1: Пробуждение
    {
        QuestData q;
        q.ID = TEXT("quest_awakening");
        q.Title = TEXT("Пробуждение");
        q.Description = TEXT("Выйти из болота и осмотреться.");
        q.State = QuestState::Active;
        q.Objectives.Add(TEXT("Выйти из болота"));
        Quests.Add(q);
    }

    // Квест 2: Первые следы
    {
        QuestData q;
        q.ID = TEXT("quest_first_traces");
        q.Title = TEXT("Первые следы");
        q.Description = TEXT("Найти записку в руинах.");
        q.State = QuestState::Locked;
        q.Objectives.Add(TEXT("Найти записку"));
        Quests.Add(q);
    }

    // Квест 3: Технологии
    {
        QuestData q;
        q.ID = TEXT("quest_technologies");
        q.Title = TEXT("Технологии");
        q.Description = TEXT("Собрать 3 части металлолома.");
        q.State = QuestState::Locked;
        q.Objectives.Add(TEXT("Собрать Scrap x3"));
        Quests.Add(q);
    }

    // Квест 4: Связь
    {
        QuestData q;
        q.ID = TEXT("quest_communication");
        q.Title = TEXT("Связь");
        q.Description = TEXT("Найти радио и батарею.");
        q.State = QuestState::Locked;
        q.Objectives.Add(TEXT("Найти радио"));
        q.Objectives.Add(TEXT("Найти батарею"));
        Quests.Add(q);
    }

    // Квест 5: Координаты
    {
        QuestData q;
        q.ID = TEXT("quest_coordinates");
        q.Title = TEXT("Координаты");
        q.Description = TEXT("Расшифровать сигнал и найти координаты Kepler-442b.");
        q.State = QuestState::Locked;
        q.Objectives.Add(TEXT("Активировать радио"));
        q.Objectives.Add(TEXT("Расшифровать сигнал"));
        Quests.Add(q);
    }

    // Квест 6: Подготовка
    {
        QuestData q;
        q.ID = TEXT("quest_preparation");
        q.Title = TEXT("Подготовка");
        q.Description = TEXT("Собрать ресурсы для корабля.");
        q.State = QuestState::Locked;
        q.Objectives.Add(TEXT("Собрать топливо"));
        q.Objectives.Add(TEXT("Собрать запчасти"));
        Quests.Add(q);
    }

    // Квест 7: Перелёт
    {
        QuestData q;
        q.ID = TEXT("quest_flight");
        q.Title = TEXT("Перелёт");
        q.Description = TEXT("Активировать корабль и улететь на Kepler-442b.");
        q.State = QuestState::Locked;
        q.Objectives.Add(TEXT("Найти корабль"));
        q.Objectives.Add(TEXT("Активировать двигатели"));
        Quests.Add(q);
    }

    // Квест 8: Неизбежность (финал)
    {
        QuestData q;
        q.ID = TEXT("quest_inevitability");
        q.Title = TEXT("Неизбежность");
        q.Description = TEXT("Финал на Kepler-442b. Узнать правду.");
        q.State = QuestState::Locked;
        q.Objectives.Add(TEXT("Выйти из корабля"));
        q.Objectives.Add(TEXT("Исследовать планету"));
        Quests.Add(q);
    }

    Debug::Log("[UQuestManager] Все квесты инициализированы");
}

void UQuestManager::ActivateQuest(const String& questID)
{
    QuestData* quest = const_cast<QuestData*>(GetQuest(questID));
    if (quest)
    {
        quest->State = QuestState::Active;
        Debug::Log(String::Format(TEXT("[UQuestManager] Квест активирован: {}"), quest->Title));
    }
}

void UQuestManager::CompleteQuest(const String& questID)
{
    QuestData* quest = const_cast<QuestData*>(GetQuest(questID));
    if (quest)
    {
        quest->State = QuestState::Completed;
        Debug::Log(String::Format(TEXT("[UQuestManager] Квест завершён: {}"), quest->Title));
    }
}

void UQuestManager::FailQuest(const String& questID)
{
    QuestData* quest = const_cast<QuestData*>(GetQuest(questID));
    if (quest)
    {
        quest->State = QuestState::Failed;
        Debug::Log(String::Format(TEXT("[UQuestManager] Квест провален: {}"), quest->Title));
    }
}

bool UQuestManager::IsQuestCompleted(const String& questID) const
{
    const QuestData* quest = GetQuest(questID);
    return quest && quest->State == QuestState::Completed;
}

bool UQuestManager::IsQuestActive(const String& questID) const
{
    const QuestData* quest = GetQuest(questID);
    return quest && quest->State == QuestState::Active;
}

const QuestData* UQuestManager::GetQuest(const String& questID) const
{
    for (int32 i = 0; i < Quests.Count(); i++)
    {
        if (Quests[i].ID == questID)
        {
            return &Quests[i];
        }
    }
    return nullptr;
}

void UQuestManager::CompleteObjective(const String& questID, const String& objectiveID)
{
    QuestData* quest = const_cast<QuestData*>(GetQuest(questID));
    if (quest && quest->State == QuestState::Active)
    {
        for (int32 i = 0; i < quest->Objectives.Count(); i++)
        {
            if (quest->Objectives[i] == objectiveID)
            {
                quest->CompletedObjectives.Add(objectiveID);
                Debug::Log(String::Format(TEXT("[UQuestManager] Цель выполнена: {}"), objectiveID));

                // Проверка завершения всех целей
                if (quest->CompletedObjectives.Count() >= quest->Objectives.Count())
                {
                    CompleteQuest(questID);
                }
                break;
            }
        }
    }
}

Array<QuestData> UQuestManager::GetActiveQuests() const
{
    Array<QuestData> active;
    for (int32 i = 0; i < Quests.Count(); i++)
    {
        if (Quests[i].State == QuestState::Active)
        {
            active.Add(Quests[i]);
        }
    }
    return active;
}

void UQuestManager::Serialize(BitStream* stream) const
{
    stream->WriteInt32(Quests.Count());
    for (int32 i = 0; i < Quests.Count(); i++)
    {
        stream->WriteString(Quests[i].ID);
        stream->WriteInt32((int32)Quests[i].State);
    }
}

void UQuestManager::Deserialize(BitStream* stream)
{
    int32 count = stream->ReadInt32();
    for (int32 i = 0; i < count; i++)
    {
        String id = stream->ReadString();
        QuestState state = (QuestState)stream->ReadInt32();
        QuestData* quest = const_cast<QuestData*>(GetQuest(id));
        if (quest)
        {
            quest->State = state;
        }
    }
}
