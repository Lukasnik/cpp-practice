@echo off
g++ src/main.cpp src/MovePaddle.cpp src/CreateBricks.cpp src/Collisions.cpp src/UI.cpp src/Logic.cpp -Iinclude -o main.exe -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
if %errorlevel% equ 0 main.exe