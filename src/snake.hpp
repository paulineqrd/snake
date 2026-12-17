#include <vector>
#include "position.hpp"
#include <string>
#include <chrono>
#pragma once

struct Board;

enum class Direction{
    Up,
    Down,
    Left,
    Right
};

struct Modifier
{
    std::string name{};
    Position position{};
    char symbol{};
    int value{};

    int time{5000};
    std::chrono::steady_clock::time_point endTime{};
    bool isActive{false};
};

struct Snake
{
    std::vector<Position> body;
    Direction direction;
    int score{0};
    Modifier modifier{};
};

Snake make_snake(Position start, int initial_size);
Position head(Snake const& snake);
Position next_head_position(Snake const& snake);
void move_snake(Snake& snake, Board const& board, bool grow = false);
void handle_snake_input(Snake &snake);
bool collides_with_itself(Snake const& snake);
void change_direction(Snake& snake, Direction new_direction);
