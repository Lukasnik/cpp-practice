#pragma once
#include <vector>
#include <iostream>
#include "raylib.h"
#include "GameObjects.h"

void ShowMenu(GameState& state);
void ShowGameOver(GameState& state, Ball& bl, Paddle& p, Rectangle& player, std::vector<Brick>& bricks, Brick& b);
void ShowWin(GameState& state, Ball& bl, Paddle& p, Rectangle& player, std::vector<Brick>& bricks, Brick& b);