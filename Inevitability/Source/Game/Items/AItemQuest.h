#pragma once

/**
 * AItemQuest — Квестовый предмет (записка, батарея, ключ-карта).
 * Нужен для прогрессии сюжета.
 */

#include "AItemBase.h"

API_CLASS()
class INEVITABILITY_API AItemQuest : public AItemBase
{
    API_BODY()
public:
    AItemQuest();

    // ── Свойства квестового предмета ──
    
    API_FIELD()
    String QuestID = TEXT("");

    API_FIELD()
    String DialogueText = TEXT("");

    API_FIELD()
    bool bTriggersDialogue = false;

    // ── Методы ──
    
    void OnStartup() override;

    /// Подбор квестового предмета
    void OnPickup(APlayerCharacter* player) override;

    /// Использование квестового предмета
    void OnUse(APlayerCharacter* player) override;
};
