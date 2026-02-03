#include <cstdlib>
#include <ctime>
#include "apple.hpp"


Apple::Apple(int screen_width, int screen_height, int taille_dessin) : screen_width(screen_width), screen_height(screen_height), taille_dessin(taille_dessin){
    spawn();
} 


void Apple::spawn(){

    int nombre_case_x = screen_width / taille_dessin;
    int random_x = std::rand() % nombre_case_x;

    int nombre_case_y = screen_height / taille_dessin;
    int random_y = std::rand() % nombre_case_y;

    this->x = random_x * taille_dessin; 
    this->y = random_y * taille_dessin; 
}

Apple::~Apple(){
    
}

int Apple::get_x() const{
    return this->x;
}


int Apple::get_y() const{
    return this->y;
}