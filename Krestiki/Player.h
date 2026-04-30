#pragma once
#include <string>
#include "Field.h"
#include "Platform.h"

class Player
{
protected:
    std::string name;
    Field* battleField;
    CellType symbol;
public:
    Player(std::string name, CellType symbol);
    Player();

    std::string& Name();
    Field*& BattleField();
    CellType& Symbol();

    virtual Point Move() = 0;
    virtual void SetSymbol(CellType type) = 0;
};

class HumanPlayer : public Player
{
    IPlayerPlatform* playerPlatform;
public:
    HumanPlayer(std::string name, CellType symbol, IPlayerPlatform* playerPlatform);

    Point Move() override;
    void SetSymbol(CellType type) override;
};

class ComputerPlayer : public Player
{
public:
    ComputerPlayer(std::string name, CellType symbol);

    Point Move() override;
    void SetSymbol(CellType type) override;
};