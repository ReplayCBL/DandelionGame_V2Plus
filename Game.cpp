#include "Game.h"
#include <cstdlib>
#include <ctime>

Game::Game()
{
    window = nullptr;
    renderer = nullptr;

    running = true;
    gameOver = false;
    playerWon = false;

    turnCount = 0;
    lastDirRow = 0;
    lastDirCol = 0;

    directions = {
        {-1, 0},  // Nord
        {1, 0},   // Sud
        {0, -1},  // Ouest
        {0, 1},   // Est
        {-1, -1}, // Nord-Ouest
        {-1, 1},  // Nord-Est
        {1, -1},  // Sud-Ouest
        {1, 1}    // Sud-Est
    };

    srand(static_cast<unsigned int>(time(nullptr)));
}

Game::~Game()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

bool Game::Init()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        return false;
    }

    window = SDL_CreateWindow("Dandelion Game V2 Plus", 700, 600, 0);

    if (!window)
    {
        return false;
    }

    renderer = SDL_CreateRenderer(window, nullptr);

    if (!renderer)
    {
        return false;
    }

    UpdateWindowTitle();

    return true;
}

void Game::Run()
{
    while (running)
    {
        HandleEvents();
        Render();
        SDL_Delay(16);
    }
}

void Game::HandleEvents()
{
    SDL_Event e;

    while (SDL_PollEvent(&e))
    {
        if (e.type == SDL_EVENT_QUIT)
        {
            running = false;
        }

        if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && !gameOver)
        {
            int cellSize = 80;
            int offsetX = 100;
            int offsetY = 100;

            int col = static_cast<int>((e.button.x - offsetX) / cellSize);
            int row = static_cast<int>((e.button.y - offsetY) / cellSize);

            if (row >= 0 && row < Board::Size && col >= 0 && col < Board::Size)
            {
                // Règle 4 : Le joueur plante un pissenlit, puis le vent souffle.
                board.PlaceDandelion(row, col);

                WindTurn();

                turnCount++;

                CheckGame();

                UpdateWindowTitle();
            }
        }

        if (e.type == SDL_EVENT_KEY_DOWN)
        {
            if (e.key.key == SDLK_ESCAPE)
            {
                running = false;
            }
        }
    }
}

// Note : Une première idée était de choisir une direction aléatoire à chaque tour sans restriction.
// Après discussion et validation avec assistance IA, une meilleure approche a été utilisée,
// en stockant les directions et en les supprimant après utilisation.
// Cela permet de respecter la règle : chaque direction ne peut être utilisée qu’une seule fois.
void Game::WindTurn()
{
    // Règle 2 : Le vent choisit une direction aléatoire parmi celles restantes.
    // Chaque direction ne peut être utilisée qu’une seule fois.

    if (directions.empty())
    {
        return;
    }

    int index = rand() % directions.size();
    auto dir = directions[index];

    lastDirRow = dir.first;
    lastDirCol = dir.second;

    board.Spread(dir.first, dir.second);

    // La direction utilisée est retirée pour éviter qu’elle soit utilisée une deuxième fois.
    directions.erase(directions.begin() + index);
}

void Game::CheckGame()
{
    // Règle 7 : Si toute la grille est remplie, les pissenlits gagnent.
    if (board.IsFull())
    {
        gameOver = true;
        playerWon = true;
    }
    // Règle 6 : Chaque joueur a droit à 7 coups.
    // Règle 8 : Si la grille n’est pas pleine après 7 coups, le vent gagne.
    else if (turnCount >= 7)
    {
        gameOver = true;
        playerWon = false;
    }
}

void Game::Render()
{
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    SDL_RenderClear(renderer);

    int cellSize = 80;
    int offsetX = 100;
    int offsetY = 100;

    for (int r = 0; r < Board::Size; r++)
    {
        for (int c = 0; c < Board::Size; c++)
        {
            SDL_FRect rect = {
                static_cast<float>(offsetX + c * cellSize),
                static_cast<float>(offsetY + r * cellSize),
                static_cast<float>(cellSize),
                static_cast<float>(cellSize)
            };

            CellType cell = board.GetCell(r, c);

            if (cell == CellType::Empty)
            {
                // Gris : case vide
                SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
            }
            else if (cell == CellType::Seed)
            {
                // Vert : graine
                SDL_SetRenderDrawColor(renderer, 0, 180, 0, 255);
            }
            else if (cell == CellType::Dandelion)
            {
                // Jaune : pissenlit
                SDL_SetRenderDrawColor(renderer, 255, 210, 0, 255);
            }

            SDL_RenderFillRect(renderer, &rect);

            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderRect(renderer, &rect);
        }
    }

    SDL_RenderPresent(renderer);
}

void Game::UpdateWindowTitle()
{
    std::string title = "Dandelion Game V2 Plus | Turn: " + std::to_string(turnCount) +
                        "/7 | Wind: " + GetDirectionText(lastDirRow, lastDirCol);

    if (gameOver)
    {
        if (playerWon)
        {
            title += " | PISSENLITS WIN";
        }
        else
        {
            title += " | WIND WINS";
        }
    }

    SDL_SetWindowTitle(window, title.c_str());
}

std::string Game::GetDirectionText(int r, int c) const
{
    if (r == -1 && c == 0) return "North";
    if (r == 1 && c == 0) return "South";
    if (r == 0 && c == -1) return "West";
    if (r == 0 && c == 1) return "East";
    if (r == -1 && c == -1) return "North-West";
    if (r == -1 && c == 1) return "North-East";
    if (r == 1 && c == -1) return "South-West";
    if (r == 1 && c == 1) return "South-East";

    return "None";
}