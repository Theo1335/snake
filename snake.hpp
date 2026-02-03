#ifndef SNAKE_HPP
#define SNAKE_HPP
#include <SDL2/SDL.h>
#include <iostream>
#include <cassert>

class Snake{
    public:
        struct Segment
        {
            int x, y;
        };

        Snake(int init_height, int init_width, int init_x, int init_y, int init_size, int init_capacity, int init_taille_desin);
        ~Snake();

        void move();
        void change_dir(int dx, int dy);
        void grow();

        bool check_collision();
        
        
        int get_head_x() const;
        int get_head_y() const;
        int get_size() const;
        int get_taille_dessin() const;
        const Segment* get_body(int &body_size) const;
    
    private:
       
        Segment* body;
        int head_x, head_y;
        int dir_x, dir_y;
        int size;
        int capacity;
        int screen_height, screen_width;
        int taille_dessin;
        
        void resize();

};



#endif