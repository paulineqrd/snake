#include "game.hpp"
#include <cstdlib>

bool is_inside(Board const &board, Position p)
{
    return p.x >= 0 && p.x < board.width && p.y >= 0 && p.y < board.height;
}

void update(Game &game)
{
    if (!is_inside(game.board, next_head_position(game.snake)))
    {
        game.running = false;
        return;
    }

    move_snake(game.snake);
    if (collides_with_itself(game.snake))
    {
        game.running = false;
    };

    Position const snake_head = head(game.snake);

    if (snake_head.x == game.food.x && snake_head.y == game.food.y)
    {
        spawn_food(game);
    }
}

void spawn_food(Game &game)
{
    bool food_spawned = false;
    Position food_position;

    while (!food_spawned)
    {
        food_position.x = std::rand() % game.board.width;
        food_position.y = std::rand() % game.board.height;

        bool collides_with_snake = false;
        for (const Position &p : game.snake.body)
        {
            if (p.x == food_position.x && p.y == food_position.y)
            {
                collides_with_snake = true;
                game.snake.score += 10;
                break;
            }
        }

        if (!collides_with_snake)
        {
            food_spawned = true;
        }
    }
    game.food = food_position;
}