#pragma once
#include <iostream>
#include "Console.h"
#include "View.h"
#include "Platform.h"

class GameConsolePlatform : public IGamePlatform
{
    const int cellSize{ 3 };
    const int fieldSize{ 3 };
    const int margin{ 2 };
    const int rowStart{ 3 };
    const int columnStart{ 5 };
public:
    std::string SetupGame() override;
    void ViewGame() override;
    void ViewMove(Point point, bool currentPlayer) override;
    void GameOver(std::string winner) override;
};

class PlayerConsolePlatform : public IPlayerPlatform
{
    const int cellSize{ 3 };
    const int fieldSize{ 3 };
    const int margin{ 2 };
    const int rowStart{ 3 };
    const int columnStart{ 5 };
public:
    Point Move() override;
};