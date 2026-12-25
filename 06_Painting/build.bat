@echo off
g++ src/main.cpp src/Canvas.cpp -Iinclude -o main.exe -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
if %errorlevel% equ 0 main.exe