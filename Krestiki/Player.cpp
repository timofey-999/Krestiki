#include "Player.h"

Player::Player(std::string name, CellType symbol)
    : name{ name },
    battleField{ new Field() },
    symbol{ symbol } {
}

Player::Player()
    : Player("Player", CellType::Cross) {
}

std::string& Player::Name()
{
    return this->name;
}

Field*& Player::BattleField()
{
    return this->battleField;
}

CellType& Player::Symbol()
{
    return this->symbol;
}

HumanPlayer::HumanPlayer(std::string name, CellType symbol, IPlayerPlatform* playerPlatform)
    : Player(name, symbol), playerPlatform{ playerPlatform } {
}

Point HumanPlayer::Move()
{
    return this->playerPlatform->Move();
}

void HumanPlayer::SetSymbol(CellType type)
{
    this->symbol = type;
}

ComputerPlayer::ComputerPlayer(std::string name, CellType symbol)
    : Player(name, symbol) {
}

Point ComputerPlayer::Move()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (!battleField->GetCell(i, j)->IsUsed())
                return Point{ i, j };
        }
    }
    return Point{ 0, 0 };
}

void ComputerPlayer::SetSymbol(CellType type)
{
    this->symbol = type;
}
