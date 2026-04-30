#pragma once

struct Point
{
    int row{};
    int column{};
};

enum class CellType
{
    Empty,
    Cross,
    Zero
};

class Cell
{
    Point point;
    CellType type;
    bool isUsed;
public:
    Cell(Point point);
    Cell(int row, int column);
    Cell();

    CellType& Type();
    bool& IsUsed();
};
