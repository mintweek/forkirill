#include "AItemQuest.h"
#include "../Player/APlayerCharacter.h"
#include "Engine/Debug/DebugLog.h"

AItemQuest::AItemQuest()
{
    ItemType = ItemType::Quest;
    bIsQuestItem = true;
    ItemColor = Color(1.0f, 0.8f, 0.2f); // Золотой
}

void AItemQuest::OnStartup()
{
    Super::OnStartup();

    Debug::Log(String::Format(TEXT("[AItemQuest] Квестовый предмет создан: {}"), ItemName));
}

void AItemQuest::OnPickup(APlayerCharacter* player)
{
    if (!player) return;

    Debug::Log(String::Format(TEXT("[AItemQuest] Квестовый предмет подобран: {}"), ItemName));

    // Завершение квеста
    if (!QuestID.IsEmpty())
    {
        Debug::Log(String::Format(TEXT("[AItemQuest] Квест завершён: {}"), QuestID));

        // В реальном проекте:
        // QuestManager->CompleteQuest(QuestID);
    }

    // Показ диалога
    if (bTriggersDialogue && !DialogueText.IsEmpty())
    {
        Debug::Log(String::Format(TEXT("[AItemQuest] Диалог: {}"), DialogueText));

        // В реальном проекте:
        // DialogueSystem->ShowDialogue(DialogueText);
    }

    // Удаление предмета
    Destroy();
}

void AItemQuest::OnUse(APlayerCharacter* player)
{
    if (!player) return;

    Debug::Log(String::Format(TEXT("[AItemQuest] Квестовый предмет использован: {}"), ItemName));

    // Показ информации о предмете
    if (!DialogueText.IsEmpty())
    {
        Debug::Log(String::Format(TEXT("[AItemQuest] Текст: {}"), DialogueText));
    }
}
