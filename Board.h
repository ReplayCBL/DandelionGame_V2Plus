#pragma once
#include "Cell.h"
#include <array>

class Board
{
public:
    static const int Size = 5;

    Board();

    void PlaceDandelion(int row, int col);
    void Spread(int dRow, int dCol);

    bool IsFull() const;
    CellType GetCell(int row, int col) const;

private:
    // Encapsulation : la grille est privée et modifiée seulement avec les méthodes publiques.
    std::array<std::array<CellType, Size>, Size> grid;
};