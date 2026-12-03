#include "Log.h"

Log::Log(float x, float y, float speed)
{
    body.setSize(Vector2f(120.f, 50.f));
    body.setFillColor(Color(139, 69, 19));

    body.setPosition(x, y);

    this->speed = speed;
}

void Log::update()
{
    body.move(speed, 0);

    if (body.getPosition().x > 1200)
    {
        body.setPosition(
            -120,
            body.getPosition().y
        );
    }
}

void Log::draw(RenderWindow& window)
{
    window.draw(body);
}

RectangleShape& Log::getBody()
{
    return body;
}