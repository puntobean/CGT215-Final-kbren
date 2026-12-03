#pragma once

#include <SFML/Graphics.hpp>

using namespace sf;

class Lizard
{
private:
    Texture lizardTexture;
    Sprite body;
    float hopSpeed;
    bool movingRight;

public:
    Lizard();

    void setPosition(float x, float y);

    void update(
        float leftBound,
        float rightBound
    );

    void draw(RenderWindow& window);

    Sprite& getBody();
};