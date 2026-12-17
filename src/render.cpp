#include "render.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <terminal_ctrl.hpp>

void render(Game const &game)
{
    std::string frame{"Snake\nAppuyez sur Echap pour quitter\n Score : " + std::to_string(game.snake.score) + "\n"};

    int const w{game.board.width + 2};
    int const h{game.board.height + 2};
    std::vector<std::string> grid(h, std::string(w, ' '));

    for (Position const &p : game.snake.body)
    {
        grid[p.y + 1][p.x + 1] = 'o';
    }
    Position const snake_head{head(game.snake)};
    grid[snake_head.y + 1][snake_head.x + 1] = 'O';

    grid[game.food.y + 1][game.food.x + 1] = '.';

    grid[game.snake.modifier.position.y + 1][game.snake.modifier.position.x + 1] = game.snake.modifier.symbol;

    for (int i = 0; i < h; i++)
    {
        for (int j = 0; j < w; j++)
        {
            if (i == 0 || i == h - 1 || j == 0 || j == w - 1)
            {
                if (game.snake.modifier.isActive && game.snake.modifier.name == "ghost")
                {
                    if (i == 0 || i == h - 1)
                    {
                        grid[i][j] = '-';
                    }
                    else
                    {
                        grid[i][j] = '|';
                    }
                }
                else
                {
                    grid[i][j] = '#';
                }
            }
        }
    }

    for (std::string const &line : grid)
    {
        frame += line;
        frame += '\n';
    }

    terminal_ctrl::set_cursor_position(1, 1);
    std::cout << frame << std::flush;
}