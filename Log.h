#pragma once

#include <SFML/Graphics.hpp>

using namespace sf;

class Log
{
private:
    RectangleShape body;
    float speed;

public:
    Log(float x, float y, float speed);

    void update();

    void draw(RenderWindow& window);

    RectangleShape& getBody();
};
