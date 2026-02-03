#ifndef GAME_HPP
#define GAME_HPP

#include <SDL2/SDL.h>
#include <iostream>

#include "snake.hpp"
#include "apple.hpp"


class Game{
    private:
        SDL_Window* window;
        SDL_Renderer* renderer;
        bool running;
        int screenWidth, screenHeight;
        Snake snake;
        Apple apple;
        
    public:
        Game(int width = 800, int height = 800);
        ~Game();

        bool init();
        void handleEvents();
        void update();
        void render();
        void clean();
        bool isRunning() const;
        void is_eat();
        int get_Width() const;
        int get_Height() const;

};


#endif