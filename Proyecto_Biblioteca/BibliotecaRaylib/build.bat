@echo off
gcc src/main.c src/biblioteca.c src/ui.c -o biblioteca.exe -I./src -lraylib -lopengl32 -lgdi32 -lwinmm
if %errorlevel% equ 0 (
    echo Compilacion exitosa.
    biblioteca.exe
) else (
    echo Error de compilacion.
)
pause
