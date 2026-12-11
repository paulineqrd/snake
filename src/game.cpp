#include "game.hpp"

void update(Game& game)
{
    move_snake(game.snake);
    if (collides_with_itself(game.snake))
    {
        game.running = false;
    }


    // + murs et nourriture
}