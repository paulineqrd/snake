#include <iostream>
#include "snake.hpp"
#include "game.hpp"
#include <terminal_ctrl.hpp>

bool is_opposite(Direction a, Direction b)
{
    return (a == Direction::Up && b == Direction::Down) || (a == Direction::Down && b == Direction::Up) || (a == Direction::Left && b == Direction::Right) || (a == Direction::Right && b == Direction::Left);
}

Snake make_snake(Position start, int initial_size)
{
    Snake snake{};
    for (int i = 0; i < initial_size; i++)
    {
        snake.body.push_back({start.x - i, start.y});
    }
    return snake;
}

Position head(Snake const &snake)
{
    return snake.body[0];
}

Position next_head_position(Snake const &snake)
{
    Position next{head(snake)};
    switch (snake.direction)
    {
    case Direction::Up:
        next.y -= 1;
        break;
    case Direction::Down:
        next.y += 1;
        break;
    case Direction::Left:
        next.x -= 1;
        break;
    case Direction::Right:
        next.x += 1;
        break;
    }
    return next;
}

void move_snake(Snake &snake, Board const &board, bool grow)
{
    Position next = next_head_position(snake);

    bool const ghost = snake.modifier.name == "ghost" &&
                       snake.modifier.isActive;

    if (ghost)
    {
        if (next.x < 0)
            next.x = board.width - 1;

        if (next.x >= board.width)
            next.x = 0;

        if (next.y < 0)
            next.y = board.height - 1;

        if (next.y >= board.height)
            next.y = 0;
    }

    if (grow && !(snake.modifier.name == "freeze" && snake.modifier.isActive))
    {
        snake.body.push_back(snake.body.back());
    }

    for (std::size_t i = snake.body.size() - 1; i > 0; i--)
    {
        snake.body[i] = snake.body[i - 1];
    }
    snake.body[0] = next;
}

void handle_snake_input(Snake &snake)
{
    std::optional<terminal_ctrl::KeyCode> const key{
        terminal_ctrl::get_key_non_blocking()};

    switch (key.value_or(terminal_ctrl::KeyCode::UNKNOWN))
    {
    case terminal_ctrl::KeyCode::KEY_UP:
        change_direction(snake, Direction::Up);
        break;

    case terminal_ctrl::KeyCode::KEY_DOWN:
        change_direction(snake, Direction::Down);
        break;

    case terminal_ctrl::KeyCode::KEY_LEFT:
        change_direction(snake, Direction::Left);
        break;

    case terminal_ctrl::KeyCode::KEY_RIGHT:
        change_direction(snake, Direction::Right);
        break;

    default:
        break;
    }
}

bool collides_with_itself(Snake const &snake)
{
    Position const h{head(snake)};
    for (std::size_t i = 1; i < snake.body.size(); i++)
    {
        if (snake.body[i].x == h.x && snake.body[i].y == h.y)
        {
            return true;
        }
    }
    return false;
};

void change_direction(Snake &snake, Direction new_direction)
{
    if (!is_opposite(snake.direction, new_direction))
    {
        snake.direction = new_direction;
    }
};