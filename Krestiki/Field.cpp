#include "Field.h"
#include "Console.h"

Field::Field()
{
    for (int row{}; row < this->size; row++)
    {
        std::vector<Cell*> line;
        for (int column{}; column < this->size; column++)
            line.push_back(new Cell(row, column));
        this->cells.push_back(line);
    }
}

Field::~Field()
{
    for (auto& line : cells)
        for (auto& cell : line)
            delete cell;
}

void Field::SetCellType(Point point, CellType type)
{
    cells[point.row][point.column]->Type() = type;
}

void Field::SetCellType(int row, int column, CellType type)
{
    this->SetCellType(Point{ row, column }, type);
}

void Field::SetCellUsed(Point point)
{
    this->cells[point.row][point.column]->IsUsed() = true;
}

void Field::SetCellUsed(int row, int column)
{
    this->SetCellUsed(Point{ row, column });
}

Cell*& Field::GetCell(Point point)
{
    return cells[point.row][point.column];
}

Cell*& Field::GetCell(int row, int column)
{
    return this->GetCell(Point{ row, column });
}

HitType Field::CheckMove(Point point, CellType type)
{
    if (cells[point.row][point.column]->IsUsed())
        return HitType::Miss;

    cells[point.row][point.column]->Type() = type;
    cells[point.row][point.column]->IsUsed() = true;

    for (int i = 0; i < size; i++)
    {
        if (cells[i][0]->Type() == type &&
            cells[i][1]->Type() == type &&
            cells[i][2]->Type() == type)
            return HitType::Win;

        if (cells[0][i]->Type() == type &&
            cells[1][i]->Type() == type &&
            cells[2][i]->Type() == type)
            return HitType::Win;
    }

    if (cells[0][0]->Type() == type &&
        cells[1][1]->Type() == type &&
        cells[2][2]->Type() == type)
        return HitType::Win;

    if (cells[0][2]->Type() == type &&
        cells[1][1]->Type() == type &&
        cells[2][0]->Type() == type)
        return HitType::Win;

    if (IsFull())
        return HitType::Win;

    return HitType::Hit;
}

bool Field::IsFull()
{
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            if (!cells[i][j]->IsUsed())
                return false;
    return true;
}



void Field::Clear()
{
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
        {
            cells[i][j]->Type() = CellType::Empty;
            cells[i][j]->IsUsed() = false;
        }
}
