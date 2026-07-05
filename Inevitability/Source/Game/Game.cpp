#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Engine/Level.h"
#include "Engine/PlayerController.h"
#include "Engine/Camera/Camera.h"
#include "Engine/Lights/DirectionalLight.h"
#include "Engine/Lights/SkyLight.h"
#include "Engine/PostProcess/PostProcessVolume.h"
#include "Engine/Procedural/Terrain.h"
#include "Engine/Audio/AudioListener.h"
#include "Engine/Debug/DebugLog.h"

// Подключаем наши классы
#include "Player/APlayerCharacter.h"
#include "Player/ASurvivalComponent.h"
#include "Items/AItemBase.h"
#include "Items/AItemFood.h"
#include "Items/AItemWeapon.h"
#include "Items/AItemQuest.h"
#include "Enemies/AEnemyMutant.h"
#include "Quests/UQuestManager.h"

/**
 * Game — Основной класс игры "Неизбежность".
 * Инициализирует мир, персонажа, предметы, врагов.
 */

class INEVITABILITY_API AGameInstance : public GameInstance
{
public:
    // ── Компоненты ──
    
    UQuestManager* QuestManager = nullptr;
    APlayerCharacter* Player = nullptr;

    // ── Инициализация ──
    
    void OnStartup() override
    {
        Super::OnStartup();

        Debug::Log("═══════════════════════════════════════════");
        Debug::Log("  НЕИЗБЕЖНОСТЬ — Inevitability");
        Debug::Log("  237 лет спустя...");
        Debug::Log("═══════════════════════════════════════════");

        // Создание мира
        InitializeWorld();

        // Создание персонажа
        InitializePlayer();

        // Создание предметов
        InitializeItems();

        // Создание врагов
        InitializeEnemies();

        // Создание квестового менеджера
        InitializeQuests();

        // Настройка освещения
        InitializeLighting();

        Debug::Log("[Game] Игра инициализирована. Удачи, Вортаков.");
    }

private:
    // ── Инициализация мира ──
    
    void InitializeWorld()
    {
        Debug::Log("[Game] Создание мира...");

        // В реальном проекте:
        // - Загрузка уровня Content/Maps/Map_Swamp
        // - Создание Terrain 512x512
        // - Размещение декораций (деревья, камни, кусты)
        // - Настройка воды

        Debug::Log("[Game] Мир создан: Болото");
    }

    // ── Инициализация игрока ──
    
    void InitializePlayer()
    {
        Debug::Log("[Game] Создание персонажа...");

        // Создание персонажа
        Player = GetWorld()->SpawnActor<APlayerCharacter>();
        Player->SetActorPosition(Vector3(0, 0, 100.0f));

        // Привязка камеры к игроку
        Camera* mainCamera = GetWorld()->GetFirstPlayerController()->GetCamera();
        mainCamera->SetParent(Player->PlayerCamera);

        Debug::Log("[Game] Вортаков создан");
    }

    // ── Инициализация предметов ──
    
    void InitializeItems()
    {
        Debug::Log("[Game] Размещение предметов...");

        // Еда
        for (int32 i = 0; i < 5; i++)
        {
            AItemFood* food = GetWorld()->SpawnActor<AItemFood>();
            food->SetActorPosition(Vector3(
                Math::RandRange(-500.0f, 500.0f),
                Math::RandRange(-500.0f, 500.0f),
                50.0f
            ));
            food->FoodType = TEXT("Консервы");
            food->HungerRestoreAmount = 30.0f;
        }

        // Вода
        for (int32 i = 0; i < 3; i++)
        {
            AItemFood* water = GetWorld()->SpawnActor<AItemFood>();
            water->SetActorPosition(Vector3(
                Math::RandRange(-500.0f, 500.0f),
                Math::RandRange(-500.0f, 500.0f),
                50.0f
            ));
            water->FoodType = TEXT("Фляга воды");
            water->HungerRestoreAmount = 0.0f;
            water->HealthRestoreAmount = 0.0f;
        }

        // Нож
        AItemWeapon* knife = GetWorld()->SpawnActor<AItemWeapon>();
        knife->SetActorPosition(Vector3(100, 100, 50.0f));
        knife->WeaponType = TEXT("Нож");
        knife->Damage = 15.0f;

        // Записка (квестовый предмет)
        AItemQuest* note = GetWorld()->SpawnActor<AItemQuest>();
        note->SetActorPosition(Vector3(300, 200, 50.0f));
        note->ItemName = TEXT("Записка");
        note->QuestID = TEXT("quest_first_traces");
        note->DialogueText = TEXT("Переселенцы улетели на Kepler-442b. Координаты: сектор 7.");

        // Батарея
        AItemQuest* battery = GetWorld()->SpawnActor<AItemQuest>();
        battery->SetActorPosition(Vector3(-200, 400, 50.0f));
        battery->ItemName = TEXT("Батарея");
        battery->QuestID = TEXT("quest_communication");

        Debug::Log("[Game] Предметы размещены");
    }

    // ── Инициализация врагов ──
    
    void InitializeEnemies()
    {
        Debug::Log("[Game] Спавн мутантов...");

        for (int32 i = 0; i < 10; i++)
        {
            AEnemyMutant* mutant = GetWorld()->SpawnActor<AEnemyMutant>();
            mutant->SetActorPosition(Vector3(
                Math::RandRange(-800.0f, 800.0f),
                Math::RandRange(-800.0f, 800.0f),
                100.0f
            ));
            mutant->Health = 50.0f + Math::Rand() * 50.0f;
            mutant->Damage = 10.0f + Math::Rand() * 10.0f;
        }

        Debug::Log("[Game] 10 мутантов создано");
    }

    // ── Инициализация квестов ──
    
    void InitializeQuests()
    {
        Debug::Log("[Game] Создание квестового менеджера...");

        QuestManager = GetWorld()->SpawnActor<UQuestManager>();
        QuestManager->InitializeQuests();

        Debug::Log("[Game] 8 квестов инициализировано");
    }

    // ── Инициализация освещения ──
    
    void InitializeLighting()
    {
        Debug::Log("[Game] Настройка освещения...");

        // Направленный свет (солнце)
        DirectionalLight* sun = GetWorld()->SpawnActor<DirectionalLight>();
        sun->SetActorRotation(Quaternion::Euler(-45, 30, 0));
        sun->SetColor(Color(1.0f, 0.8f, 0.6f)); // Тёплый свет
        sun->SetIntensity(1.5f);

        // Sky Light
        SkyLight* skyLight = GetWorld()->SpawnActor<SkyLight>();
        skyLight->SetIntensity(0.3f);

        // Fog (Exponential Height Fog)
        // В реальном проекте: настройка через Post Process Volume

        Debug::Log("[Game] Освещение настроено");
    }
};

// Точка входа
IMPLEMENT_GAME_MAIN(AGameInstance);
