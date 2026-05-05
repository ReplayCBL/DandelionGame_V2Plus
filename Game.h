#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <string>
#include "Board.h"

class Game
{
public:
    Game();
    ~Game();

    bool Init();
    void Run();

private:
    void HandleEvents();
    void Render();
    void WindTurn();
    void CheckGame();
    void UpdateWindowTitle();

    std::string GetDirectionText(int r, int c) const;

    SDL_Window* window;
    SDL_Renderer* renderer;

    bool running;
    bool gameOver;
    bool playerWon;

    // Composition : Game contient un Board pour gérer l’état de la grille.
    Board board;

    int turnCount;
    int lastDirRow;
    int lastDirCol;

    std::vector<std::pair<int, int>> directions;
};