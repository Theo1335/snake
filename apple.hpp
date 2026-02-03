#ifndef APPLE_HPP
#define APPLE_HPP

class Apple
{
private:
    int x, y;
    int screen_width, screen_height;
    int taille_dessin;
public:
    Apple(int screen_width, int screen_height, int taille_dessin);
    ~Apple();

    void spawn();

    int get_x() const;
    int get_y() const;
};




#endif