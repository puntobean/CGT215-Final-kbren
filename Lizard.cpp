#include <iostream>
#include "Lizard.h"

Lizard::Lizard()
{
   if (!lizardTexture.loadFromFile("assets/lizard_icon.png"))
    {
       std::cout << "Error loading lizard texture" << std::endl;
   }

   body.setTexture(lizardTexture);

   Vector2u imageSize = lizardTexture.getSize();
   body.setScale(40.f / imageSize.x, 40.f / imageSize.y);

    hopSpeed = 1.0f;

    movingRight = true;
}

void Lizard::setPosition(float x, float y)
{
    body.setPosition(x, y);
}

void Lizard::update(
    float leftBound,
    float rightBound
)
{
    if (movingRight)
    {
        body.move(hopSpeed, 0);

        if (body.getPosition().x >= rightBound)
        {
            movingRight = false;
        }
    }
    else
    {
        body.move(-hopSpeed, 0);

        if (body.getPosition().x <= leftBound)
        {
            movingRight = true;
        }
    }
}

void Lizard::draw(RenderWindow& window)
{
    window.draw(body);
}

Sprite& Lizard::getBody()
{
    return body;
}