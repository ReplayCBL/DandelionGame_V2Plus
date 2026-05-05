#include "Board.h"

Board::Board()
{
    for (auto& row : grid)
    {
        row.fill(CellType::Empty);
    }
}

void Board::PlaceDandelion(int row, int col)
{
    // Règle 1 : Les Pissenlits jouent en premier en plaçant une fleur dans la grille.
    if (row >= 0 && row < Size && col >= 0 && col < Size)
    {
        // Règle 5 : On peut planter un pissenlit sur une case contenant déjà une graine.
        grid[row][col] = CellType::Dandelion;
    }
}

// Note : Une première approche consistait à faire propager toutes les cases non vides,
// ce qui causait une propagation excessive et déséquilibrait le jeu.
// Après validation et réflexion avec assistance IA, une meilleure solution a été retenue,
// où seules les cases de type pissenlit peuvent propager des graines.
// Cette correction permet de respecter les règles du jeu et d’obtenir un comportement plus équilibré.
void Board::Spread(int dRow, int dCol)
{
    // Règle 3 : Les graines de chaque pissenlit sont transportées dans la direction du vent.
    auto newGrid = grid;

    for (int r = 0; r < Size; r++)
    {
        for (int c = 0; c < Size; c++)
        {
            const CellBehavior& behavior = GetCellBehavior(grid[r][c]);

            // Polymorphisme : chaque type de case définit s'il peut propager ou non.
            // Dandelion peut propager, Seed et Empty ne peuvent pas.
            if (behavior.CanSpread())
            {
                int nr = r + dRow;
                int nc = c + dCol;

                // Toute case vide dans la direction du vent devient une graine.
                while (nr >= 0 && nr < Size && nc >= 0 && nc < Size)
                {
                    if (newGrid[nr][nc] == CellType::Empty)
                    {
                        newGrid[nr][nc] = CellType::Seed;
                    }

                    nr += dRow;
                    nc += dCol;
                }
            }
        }
    }

    grid = newGrid;
}

bool Board::IsFull() const
{
    for (const auto& row : grid)
    {
        for (auto cell : row)
        {
            if (cell == CellType::Empty)
            {
                return false;
            }
        }
    }

    return true;
}

CellType Board::GetCell(int row, int col) const
{
    return grid[row][col];
}