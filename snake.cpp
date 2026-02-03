#include <SDL2/SDL.h>
#include <iostream>
#include <cassert>


#include "snake.hpp"

Snake::Snake(int init_height, int init_width, int init_x, int init_y, int init_size, int init_capacity, int init_taille_dessin){
    assert(init_size > 0);
    assert(init_capacity >= init_size);

    this->head_x = init_x;
    this->head_y = init_y;
    this->size = init_size;
    this->capacity = init_capacity;
    this->body = new Segment[capacity];
    this->screen_height = init_height;
    this->screen_width = init_width;
    this->taille_dessin = init_taille_dessin;

    assert(this->body != nullptr);
    

    for(int i = 0; i < size; i++)
    {
        this->body[i] = {init_x - i, init_y};
    }

    
    this->dir_x = 1;
    this->dir_y = 0;

    //change_dir(1, 0); 
}

Snake::~Snake(){
    delete[] this->body;
    this->body = nullptr;
}

void Snake::move(){


    for (int i = size - 1; i > 0; i--)
    {
        this->body[i] = this->body[i - 1];
    }
    
    this->body[0].x += this->dir_x * this->taille_dessin;
    this->body[0].y += this->dir_y * this->taille_dessin;

    

    this->head_x = this->body[0].x;
    this->head_y = this->body[0].y;

    std::cout << "Positions du serpent :\n";
    for (int i = 0; i < size; i++) {
        std::cout << "Segment " << i << ": (" << body[i].x << ", " << body[i].y << ")\n";
    }
}

void Snake::change_dir(int dx, int dy){
    if (dx == -this->dir_x && dy == -this->dir_y)
    {
        return;
    }

    this->dir_x = dx;
    this->dir_y = dy;
    return;
}

void Snake::grow(){
    if(this->size >= this->capacity)
    {
        resize();
    }
    this->body[size] = this->body[size - 1];
    size++;  
}

void Snake::resize(){
    int new_capacity = capacity * 2;
    Segment* new_body = new Segment[new_capacity];
    assert(new_body != nullptr);

    for(int i = 0; i < this->size; i++)
    {
        new_body[i] = this->body[i];
    }

    delete[] this->body;
    this->body = new_body;
    capacity = new_capacity;
}


bool Snake::check_collision() {
    if(body[0].x >= this->screen_width || body[0].x < 0 || body[0].y >= this->screen_height || body[0].y < 0)
    {
        std::cout << "sortie" << std::endl;
        return true;
    }

    for(int i = 1; i < size; i++)
    {
        if(body[0].x == body[i].x && body[0].y == body[i].y)
        {
            
            std::cout << "mordu" << std::endl;
            return true;
        }   

    }

    return false;
}

int Snake::get_head_x() const{
    return head_x;
}

int Snake::get_head_y() const{
    return head_y;
}

int Snake::get_taille_dessin() const{
    return this->taille_dessin;
}

const Snake::Segment* Snake::get_body(int &body_size) const {

    if(!body){
        body_size = 0;
        return nullptr;
    }
    
    body_size = this->size;
    return this->body;
}

int Snake::get_size() const {
    return size;
}