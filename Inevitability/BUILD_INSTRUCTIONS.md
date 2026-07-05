# Инструкция по сборке проекта "Неизбежность" (Inevitability)

## Требования к системе

- **ОС**: Windows 10/11 64-bit
- **IDE**: Visual Studio 2022 с workload "Game development with C++"
- **SDK**: .NET 8 SDK
- **RAM**: 16 GB (рекомендуется 32 GB)
- **GPU**: Поддержка DX12 или Vulkan (NVIDIA GTX 1060 / AMD RX 580 или лучше)
- **Место на диске**: ~50 GB (движок + проект)

## Шаг 1: Скачивание FlaxEngine

```bash
# Откройте PowerShell или Git Bash
cd C:\
git clone --recursive https://github.com/FlaxEngine/FlaxEngine.git
```

> **Важно**: Флаг `--recursive` обязателен для подмодулей.

## Шаг 2: Компиляция движка

1. Откройте `C:\FlaxEngine\Flax.sln` в Visual Studio 2022
2. Выберите конфигурацию **Editor.Windows** → **Release**
3. Нажмите **Build → Build Solution** (Ctrl+Shift+B)
4. Дождитесь компиляции (~30-60 минут в зависимости от железа)
5. Запустите `C:\FlaxEngine\Binaries\Editor\Windows\FlaxEditor.exe`

## Шаг 3: Создание проекта

1. В FlaxEditor: **File → New Project → C++ → Empty Project**
2. Название: `Inevitability`
3. Путь: `C:\FlaxProjects\Inevitability`
4. Нажмите **Create**

## Шаг 4: Копирование исходного кода

Скопируйте содержимое папки `Source/Game/` из этого репозитория в:

```
C:\FlaxProjects\Inevitability\Source\Game\
```

Структура должна выглядеть так:

```
Source/Game/
├── Game.cpp
├── Player/
│   ├── APlayerCharacter.h
│   ├── APlayerCharacter.cpp
│   ├── ASurvivalComponent.h
│   └── ASurvivalComponent.cpp
├── Items/
│   ├── AItemBase.h
│   ├── AItemBase.cpp
│   ├── AItemFood.h
│   ├── AItemFood.cpp
│   ├── AItemWeapon.h
│   ├── AItemWeapon.cpp
│   ├── AItemQuest.h
│   └── AItemQuest.cpp
├── Enemies/
│   ├── AEnemyMutant.h
│   └── AEnemyMutant.cpp
└── Quests/
    ├── UQuestManager.h
    └── UQuestManager.cpp
```

## Шаг 5: Настройка проекта в FlaxEditor

### 5.1 Добавление модуля

1. Откройте `Source/Game/Game.Build.cs`
2. Убедитесь, что модуль подключён:

```csharp
using Flax.Build;
using Flax.Build.NativeCpp;

public class Game : GameModule
{
    public override void Init()
    {
        base.Init();
        BuildSettings.TargetType = TargetType.Game;
    }
}
```

### 5.2 Перекомпиляция

1. В FlaxEditor: **File → Reload Solution**
2. Дождитесь перекомпиляции (~5 минут)

## Шаг 6: Создание уровня

### 6.1 Создание карты болота

1. **File → New → Level**
2. Сохраните как `Content/Maps/Map_Swamp`

### 6.2 Создание Terrain

1. **Window → Scene → Add → Terrain**
2. Настройки:
   - Size: 512x512
   - Heightmap: создайте вручную или импортируйте
   - Material: создайте материал с Base Color #1a2f1a

### 6.3 Добавление воды

1. **Add → Plane**
2. Масштаб: 512x512x1
3. Позиция: Y=0.1 (чуть выше поверхности)
4. Материал: создайте прозрачный материал (Opacity 0.7, Color #0f2e1f)

### 6.4 Размещение декораций

1. **Add → Static Mesh** (деревья, камни, кусты)
2. Используйте встроенные ассеты Flax или импортируйте свои
3. Разместите ~20 деревьев, 10 камней, 5 кустов

### 6.5 Настройка освещения

1. **Add → Directional Light** (солнце)
   - Rotation: (-45, 30, 0)
   - Color: #ffcc88
   - Intensity: 1.5

2. **Add → Sky Light**
   - Intensity: 0.3

3. **Add → Exponential Height Fog**
   - Fog Color: #2a3a2a
   - Fog Density: 0.05

## Шаг 7: Настройка персонажа

1. **Add → Player → APlayerCharacter**
2. Разместите в начальной точке (0, 0, 100)
3. Настройте камеру (First Person)

## Шаг 8: Запуск игры

1. Нажмите **Play** (F5) в FlaxEditor
2. Управляйте персонажем:
   - **WASD** — движение
   - **Shift** — бег
   - **Mouse** — обзор
   - **E** — взаимодействие
   - **I** — инвентарь
   - **Tab** — карта

## Шаг 9: Создание финальной сцены (Kepler-442b)

1. **File → New → Level**
2. Сохраните как `Content/Maps/Map_Kepler`
3. Создайте ландшафт:
   - Красная пустыня
   - Разрушенные здания
   - Дым, пожары
   - Сломанные танки, скелеты

## Шаг 10: Настройка погоды

1. Создайте C++ класс `AWeatherManager`
2. Реализуйте состояния: Clear, Fog, Snow, Blizzard
3. Настройте влияние на Cold

## Дополнительные настройки

### Сохранение игры

Используйте `JsonAsset` или `BinaryAsset` для сохранения:
- Позиция игрока
- Инвентарь
- Прогресс квестов
- Состояние выживания

### Звук

Настройте 3D positional audio:
- Шаги игрока
- Ветер
- Звуки мутантов
- Фоновая музыка

### UI (UMG)

Создайте виджеты:
- Полоски выживания (Health, Hunger, Thirst, Cold, Fatigue)
- Инвентарь
- Карта
- Диалоговые окна
- Журнал квестов

## Известные ограничения

1. **Анимации**: Заглушки (Idle, Walk, Run) — замените на реальные
2. **Модели**: Low-poly заглушки — замените на реверсированные модели
3. **Звуки**: Отсутствуют — добавьте аудио файлы
4. **Текстуры**: Базовые — создайте高质量 текстуры

## Контрибьюция

Если вы вносите изменения в код:
1. Следуйте стилю Flax Engine API
2. Добавляйте комментарии на русском
3. Каждый класс — в отдельных .h и .cpp файлах
4. Тестируйте на минимальной сцене перед коммитом

## Контакты

- Документация Flax: https://docs.flaxengine.com
- Форум: https://forum.flaxengine.com
- Discord: https://discord.gg/flax
