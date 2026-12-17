#include "game.hpp"
#include <chrono>
#include <thread>
#include <cstdlib>
#include <iostream>
#include <terminal_ctrl.hpp>
#include <string>

bool is_inside(Board const &board, Position p)
{
    return p.x >= 0 && p.x < board.width && p.y >= 0 && p.y < board.height;
}

void update(Game &game)
{
    if (game.snake.modifier.isActive &&
        std::chrono::steady_clock::now() >= game.snake.modifier.endTime)
    {
        game.snake.modifier.isActive = false;
        spawn_modifier(game);
    }

    handle_snake_input(game.snake);

    bool const ghost = game.snake.modifier.name == "ghost" &&
                       game.snake.modifier.isActive;

    Position next = next_head_position(game.snake);

    if (ghost)
    {
        if (next.x < 0)
            next.x = game.board.width - 1;

        if (next.x >= game.board.width)
            next.x = 0;

        if (next.y < 0)
            next.y = game.board.height - 1;

        if (next.y >= game.board.height)
            next.y = 0;
    }

    if (!ghost && !is_inside(game.board, next))
    {
        game.running = false;
        finish_game(game);
        return;
    }

    bool const grow = (next.x == game.food.x &&
                       next.y == game.food.y);

    bool const power = (next.x == game.snake.modifier.position.x &&
                        next.y == game.snake.modifier.position.y);

    move_snake(game.snake, game.board, grow);

    if (!ghost && collides_with_itself(game.snake))
    {
        game.running = false;
        finish_game(game);
        return;
    }

    if (grow)
    {
        game.snake.score += 10;
        spawn_food(game);
    }

    if (power && !game.snake.modifier.isActive)
    {
        game.snake.modifier.isActive = true;

        game.snake.modifier.endTime =
            std::chrono::steady_clock::now() +
            std::chrono::milliseconds(game.snake.modifier.time);

        game.snake.modifier.position = {-1, -1};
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

void random_modifier(Game &game)
{
    int random_number = std::rand() % 3 + 1;
    Modifier modifier{};

    switch (random_number)
    {
    case 1:
        modifier.name = std::string("freeze");
        modifier.symbol = 'x';
        break;
    case 2:
        modifier.name = std::string("ghost");
        modifier.symbol = '^';
        break;
    case 3:
        modifier.name = std::string("slow");
        modifier.symbol = '~';
        modifier.value = 400;
        break;
    default:
        break;
    }
    game.snake.modifier = modifier;
}

void spawn_modifier(Game &game)
{
    bool modifier_spawned = false;

    Position modifier_position;
    while (!modifier_spawned)
    {
        modifier_position.x = std::rand() % game.board.width;
        modifier_position.y = std::rand() % game.board.height;
        random_modifier(game);

        bool collides_with_snake = false;
        for (const Position &p : game.snake.body)
        {
            if (p.x == modifier_position.x && p.y == modifier_position.y)
            {
                collides_with_snake = true;
                break;
            }
        }

        if (!collides_with_snake)
        {
            modifier_spawned = true;
        }
    }
    game.snake.modifier.position = modifier_position;
}

void finish_game(Game const &game)
{
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);

    std::cout << "******************************" << std::endl;
    std::cout << "          GAME OVER           " << std::endl;
    std::cout << "******************************" << std::endl;

    std::cout << "\nVotre score : " << game.snake.score << std::endl;
}