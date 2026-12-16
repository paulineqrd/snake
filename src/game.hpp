#pragma once
#include "snake.hpp"

struct Board
{
    int width{0};
    int height{0};
};

struct Game
{
    Board board{};
    Snake snake{};
    bool running{true};
    Position food{};
};

void update(Game &game);
void spawn_food(Game &game);
void spawn_modifier(Game &game);
void finish_game(Game const &game);