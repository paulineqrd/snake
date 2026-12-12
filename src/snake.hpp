#include <vector>
#include "position.hpp"
#pragma once

enum class Direction{
    Up,
    Down,
    Left,
    Right
};

struct Snake
{
    std::vector<Position> body;
    Direction direction;
    int score{0};
};

Snake make_snake(Position start, int initial_size);
Position head(Snake const& snake);
Position next_head_position(Snake const& snake);
void move_snake(Snake& snake, bool grow = false);
bool collides_with_itself(Snake const& snake);
void change_direction(Snake& snake, Direction new_direction);

