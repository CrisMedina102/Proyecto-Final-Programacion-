@echo off
cd /d "%~dp0"
set PATH=C:\msys64\ucrt64\bin;%PATH%

echo Compilando BibliotecaRaylib...
C:\msys64\ucrt64\bin\gcc.exe .\src\main.c .\src\biblioteca.c .\src\ui.c -o .\biblioteca.exe -I.\src -IC:\msys64\ucrt64\include -LC:\msys64\ucrt64\lib -lraylib -lopengl32 -lgdi32 -lwinmm

if errorlevel 1 (
    echo.
    echo Hubo un error al compilar.
    pause
    exit /b
)

echo.
echo Ejecutando...
.\biblioteca.exe

pause
