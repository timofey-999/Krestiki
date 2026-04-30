#include "Game.h"

Game::Game(Platform* platform)
    : platform{ platform } {
}

std::vector<Player*>& Game::Players()
{
    return this->players;
}

void Game::Setup()
{
    std::string name = platform->GamePlatform()->SetupGame();

    HumanPlayer* humanPlayer = new HumanPlayer(name, CellType::Cross, platform->PlayerPlatform());
    ComputerPlayer* computerPlayer = new ComputerPlayer("Computer", CellType::Zero);

    players.push_back(humanPlayer);
    players.push_back(computerPlayer);
}

void Game::Process()
{
    HitType result;
    Point point;

    platform->GamePlatform()->ViewGame();

    while (true)
    {
        point = players[currentPlayer]->Move();

        if (players[!currentPlayer]->BattleField()->GetCell(point)->IsUsed())
            continue;

        result = players[!currentPlayer]->BattleField()->CheckMove(
            point,
            players[currentPlayer]->Symbol());

        platform->GamePlatform()->ViewMove(point, currentPlayer);

        if (result == HitType::Win)
        {
            platform->GamePlatform()->GameOver(players[currentPlayer]->Name());
            break;
        }

        currentPlayer = !currentPlayer;
    }
}