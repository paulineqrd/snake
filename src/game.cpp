#include "game.hpp"
#include <cstdlib>
#include <iostream>
#include <terminal_ctrl.hpp>

bool is_inside(Board const &board, Position p)
{
    return p.x >= 0 && p.x <= board.width && p.y >= 0 && p.y <= board.height;
}

void update(Game &game)
{
    Position const next{next_head_position(game.snake)};

    if (!is_inside(game.board, next_head_position(game.snake)))
    {
        game.running = false;
        finish_game(game);
        return;
    }

    if (collides_with_itself(game.snake))
    {
        game.running = false;
        finish_game(game);
        return;
    }

    bool const grow = (next.x == game.food.x && next.y == game.food.y);

    move_snake(game.snake, grow);

    if (grow)
    {
        game.snake.score += 10;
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

void finish_game(Game const &game)
{
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);
    std::cout << "Game Over! Votre score est : " << game.snake.score << std::endl;
}