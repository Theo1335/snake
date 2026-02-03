#include <SDL2/SDL.h>
#include <iostream>

#include "game.hpp"
#include "snake.hpp"
#include "apple.hpp"

Game::Game(int width, int height) : window(nullptr), renderer(nullptr), running(false), screenWidth(width), screenHeight(height), snake(width, height, width / 2, height / 2, 2, 10, 20), apple(width, height, 20) {}


Game::~Game(){
    clean();
}

bool Game::init(){
    if(SDL_Init(SDL_INIT_VIDEO) != 0){
        std::cerr << "Erreur SDL: " << SDL_GetError() << std::endl;
        return false;
    }

    window = SDL_CreateWindow("Snake Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, this->screenWidth, this->screenHeight, SDL_WINDOW_SHOWN);
    if(!this->window){
        std::cerr << "Erreur Fenetre SDL: " << SDL_GetError() << std::endl;
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if(!this->renderer){
        std::cerr << "Erreur SDL: " << SDL_GetError() << std::endl;
        return false;
    }

    this->running = true;
    return true;
}

void Game::handleEvents(){
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_QUIT:
                this->running = false;
                break;
            case SDL_KEYDOWN:
                if(event.key.keysym.sym == SDLK_UP){
                    snake.change_dir(0, -1);
                }
                else if(event.key.keysym.sym == SDLK_DOWN){
                    snake.change_dir(0, 1);
                }
                else if(event.key.keysym.sym == SDLK_LEFT){
                    snake.change_dir(-1, 0);
                }
                else if(event.key.keysym.sym == SDLK_RIGHT){
                    snake.change_dir(1, 0);    
                }
                
            
            default:
                break;
        }
    }   
}


void Game::update(){
    snake.move();
    std::cout << "x: "<< snake.get_head_x() << " y: "<< snake.get_head_y() << std::endl;

    is_eat();

    if(snake.check_collision() == 1){
        running = false;
        std::cout << "Game Over !" << std::endl;
    }

    

    SDL_Delay(100);

}

void Game::clean(){
    if(this->renderer){
        SDL_DestroyRenderer(this->renderer);
        this->renderer = nullptr;
    }

    if(this->window){
        SDL_DestroyWindow(this->window);
        this->window = nullptr;
    }

    SDL_Quit();
}

void Game::render(){
    SDL_SetRenderDrawColor(this->renderer, 0, 0, 0, 0);
    SDL_RenderClear(this->renderer);

    SDL_SetRenderDrawColor(this->renderer, 0, 255, 0, 255);
    
    int snake_size = snake.get_size();
    int taille_dessin = snake.get_taille_dessin();
    const Snake::Segment* body = snake.get_body(snake_size);

    for(int i = 0; i < snake_size; i++){
        SDL_Rect rect;

        rect.x = body[i].x;
        rect.y = body[i].y;
        rect.w = taille_dessin;
        rect.h = taille_dessin;

        SDL_RenderFillRect(this->renderer, &rect);
    }

    SDL_SetRenderDrawColor(this->renderer, 255, 0, 0, 255);
    SDL_Rect apple_rect = {apple.get_x(), apple.get_y(), taille_dessin, taille_dessin};
    SDL_RenderFillRect(this->renderer, &apple_rect);


    SDL_RenderPresent(this->renderer);
}

bool Game::isRunning() const {
    return running;
}

void Game::is_eat()  {
    if(snake.get_head_x() == apple.get_x() && snake.get_head_y() == apple.get_y()){
        snake.grow();
        apple.spawn();
    
    }
}

int Game::get_Height() const{
    return this->screenHeight;
}

int Game::get_Width() const{
    return this->screenWidth;
}



