#pragma once
#include "Cell.h"
#include <vector>

enum class HitType
{
    Miss,
    Hit,
    Win
};

class Field
{
    const int size{ 3 };
    std::vector<std::vector<Cell*>> cells;
public:
    Field();
    ~Field();

    void SetCellType(Point point, CellType type);
    void SetCellType(int row, int column, CellType type);

    void SetCellUsed(Point point);
    void SetCellUsed(int row, int column);

    Cell*& GetCell(Point point);
    Cell*& GetCell(int row, int column);

    HitType CheckMove(Point point, CellType type);
    bool IsFull();
    void Clear();
};
