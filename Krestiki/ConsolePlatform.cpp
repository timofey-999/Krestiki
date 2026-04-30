#include "ConsolePlatform.h"

std::string GameConsolePlatform::SetupGame()
{
    View* welcomeView = new View({ rowStart, columnStart },
        { fieldSize * cellSize + margin * 2, cellSize + margin },
        Colors::Blue, Colors::White);

    welcomeView->Show();
    welcomeView->GetConsole()->WritePosition(
        { rowStart + margin, columnStart + margin }, "Input Player's name:");

    View* textBlock = new View({ rowStart + margin * 2, columnStart + margin },
        { fieldSize * cellSize, 1 },
        Colors::Black, Colors::White);
    textBlock->Show();

    textBlock->GetConsole()->CursorPosition({ rowStart + margin * 2, columnStart + margin });
    std::string name;
    std::getline(std::cin, name);

    textBlock->Hide();
    welcomeView->Hide();

    delete textBlock;
    delete welcomeView;

    return name;
}

void GameConsolePlatform::ViewGame()
{
    int fieldWidth{ fieldSize * cellSize + margin * 2 };
    int fieldHeight{ fieldSize * cellSize + margin * 2 };

    View* fieldView = new View({ rowStart, columnStart },
        { fieldWidth, fieldHeight },
        Colors::Blue, Colors::White);
    fieldView->Show();

    for (int i = 0; i <= fieldSize; i++)
    {
        fieldView->GetConsole()->WritePosition(
            { rowStart + margin + i * cellSize, columnStart + margin },
            std::string(fieldSize * cellSize, '-'));

        fieldView->GetConsole()->WritePosition(
            { rowStart + margin, columnStart + margin + i * cellSize },
            std::string(1, '|'));
    }

    for (int i = 0; i < fieldSize; i++)
    {
        fieldView->GetConsole()->WritePosition(
            { rowStart + margin + i * cellSize + 1, columnStart + margin - 2 },
            std::to_string(i + 1));

        fieldView->GetConsole()->WritePosition(
            { rowStart + margin - 1, columnStart + margin + i * cellSize + 1 },
            std::string(1, 'A' + i));
    }
}

void GameConsolePlatform::ViewMove(Point point, bool currentPlayer)
{
    int rowPos = rowStart + margin + point.row * cellSize + 1;
    int colPos = columnStart + margin + point.column * cellSize + 1;

    char symbol = currentPlayer ? 'X' : 'O';
    Colors color = currentPlayer ? Colors::Green : Colors::Red;

    View::GetConsole()->Foreground(color);
    View::GetConsole()->WritePosition({ rowPos, colPos }, symbol);
}

void GameConsolePlatform::GameOver(std::string winner)
{
    View* messageView = new View({ rowStart + fieldSize * cellSize + margin * 2, columnStart },
        { fieldSize * cellSize, cellSize },
        Colors::DarkYellow, Colors::White);

    messageView->Show();
    messageView->GetConsole()->WritePosition(
        { rowStart + fieldSize * cellSize + margin * 2 + 1, columnStart + margin },
        "Winner: " + winner);

    messageView->GetConsole()->WritePosition(
        { rowStart + fieldSize * cellSize + margin * 2 + 2, columnStart + margin },
        "Press any key to exit...");

    View::GetConsole()->GetChar();

    delete messageView;
}

Point PlayerConsolePlatform::Move()
{
    int fieldWidth{ fieldSize * cellSize + margin * 2 };
    int fieldHeight{ fieldSize * cellSize + margin * 2 };

    int top{ rowStart + margin };
    int left{ columnStart + margin };

    View* cursorView = new View({ top, left },
        { cellSize, cellSize },
        Colors::Cyan, Colors::Cyan);
    cursorView->Show();

    Key key;
    int row = 0;
    int column = 0;

    while (true)
    {
        if (View::GetConsole()->KeyPressed())
        {
            key = (Key)View::GetConsole()->GetChar();

            switch (key)
            {
            case Key::ArrawLeft:
                if (column > 0) column--;
                else column = fieldSize - 1;
                break;
            case Key::ArrawRight:
                if (column < fieldSize - 1) column++;
                else column = 0;
                break;
            case Key::ArrawUp:
                if (row > 0) row--;
                else row = fieldSize - 1;
                break;
            case Key::ArrawDown:
                if (row < fieldSize - 1) row++;
                else row = 0;
                break;
            case Key::Enter:
            case Key::Space:
                delete cursorView;
                return Point{ row, column };
            default:
                break;
            }

            cursorView->Move({ top + row * cellSize, left + column * cellSize });
        }
    }
}