#include <chrono>
#include <iostream>
#include <limits>
#include <thread>
#include <terminal_ctrl.hpp>

#include "game.hpp"
#include "render.hpp"
#include "snake.hpp"

void show_rules();

Board menu()
{
    std::cout << "Bienvenue dans le jeu du Snake\nQue voulez-vous faire ?" << std::endl;
    std::cout << "1. JOUER\n2. Lire les regles" << std::endl;
    int choice{1};
    std::cin >> choice;

    if (choice == 1)
    {
        std::cout << "Choisissez la taille du plateau :\n1. Petit (15x15)\n2. Moyen (20x20)\n3. Grand (30x20)" << std::endl;
        int grid_size{0};
        // TODO : FAIRE VERIF POUR ENTREE
        std::cin >> grid_size;

        Board new_board{};
        switch (grid_size)
        {
        case 1:
            new_board = {15, 15};
            break;
        case 2:
            new_board = {20, 20};
            break;
        case 3:
            new_board = {30, 20};
            break;
        default:
            break;
        }

        return (new_board);
    }
    else
    {
        show_rules();
    }

    return {0, 0};
};

int main()
{
    Game game{};
    game.board = menu();
    game.snake = make_snake({game.board.width / 2, game.board.height / 2}, 3);
    spawn_food(game);
    spawn_modifier(game);
    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode{};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    while (game.running)
    {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Snake\n";
        std::cout << "Appuyez sur Echap pour quitter\n";

        update(game);
        if (!game.running)
        {
            break;
        }

        render(game);

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        // TODO : attention je crois que le touche echap ne fonctionne plus pendant le jeu
        while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
        {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE)
            {
                game.running = false;
            }
        }

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu

        std::chrono::milliseconds speed{};
        if (game.snake.modifier.name == "slow" && game.snake.modifier.isActive)
        {
            speed = std::chrono::milliseconds(game.snake.modifier.value);
        }
        else
        {
            speed = std::chrono::milliseconds(200);
        };

        std::this_thread::sleep_for(speed);
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);

    if (!game.running)
    {
        finish_game(game);

        std::cout << "\nAppuyez sur Entree pour quitter" << std::endl;

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
    }
};

void show_rules()
{
    std::cout << "LES REGLES DU SNAKE : " << std::endl;

    std::cout << "Appuyer sur Entree pour retourner au menu" << std::endl;

    while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
    {
        if (*key == terminal_ctrl::KeyCode::KEY_ENTER)
        {
            menu();
        }
    }
}