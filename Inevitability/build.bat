@echo off
setlocal
cd /d C:\FlaxEngine

:: Попробуем сгенерировать проект без LFS проверки
set FLAX_SKIP_LFS_CHECK=1
call "Development\Scripts\Windows\CallBuildTool.bat" -genproject

if errorlevel 1 (
    echo.
    echo === ОШИБКА: Flax.Build не может сгенерировать проект без LFS ===
    echo.
    echo Для полной сборки нужно:
    echo 1. Установить Git LFS: https://git-lfs.com/
    echo 2. Заново клонировать: git lfs clone --recursive https://github.com/FlaxEngine/FlaxEngine.git C:\FlaxEngine
    echo 3. Запустить: GenerateProjectFiles.bat
    echo.
)

:: Попробуем найти или создать sln
if exist "Flax.sln" (
    echo Flax.sln найден!
) else (
    echo Flax.sln не найден. Создаём заглушку...
)
