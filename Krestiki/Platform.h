#pragma once
#include <string>
#include <vector>
#include "Cell.h"

class IGamePlatform;
class IPlayerPlatform;

class Platform
{
    IGamePlatform* gamePlatform;
    IPlayerPlatform* playerPlatform;
public:
    Platform(IGamePlatform* gamePlatform, IPlayerPlatform* playerPlatform);
    IGamePlatform* GamePlatform();
    IPlayerPlatform* PlayerPlatform();
};

class IGamePlatform
{
public:
    virtual std::string SetupGame() = 0;
    virtual void ViewGame() = 0;
    virtual void ViewMove(Point point, bool currentPlayer) = 0;
    virtual void GameOver(std::string winner) = 0;
};

class IPlayerPlatform
{
public:
    virtual Point Move() = 0;
};

