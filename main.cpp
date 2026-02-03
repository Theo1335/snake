#include <cstdio>
#include <iostream>
#include <ctime>

#include "game.hpp"
#include "snake.hpp"

int main(void)
{
    std::srand(std::time(0));

    Game game;
    if(!game.init()){
        std::cerr << "Erreur lors de l'initialisation du jeu" << std::endl;
        return -1;
    }

    while (game.isRunning() == 1)
    {
        game.handleEvents();
        game.update();
        game.render();
    }

    game.clean();
    return 1;
}