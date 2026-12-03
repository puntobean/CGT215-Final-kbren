#include "Car.h"

using namespace sf;

Car::Car(float x, float y, float speed)
{
	body.setSize(Vector2f(80.f, 50.f));
	body.setFillColor(Color::Red);
	body.setPosition(x, y);

	this->speed = speed;
}

void Car::update()
{
	body.move(speed, 0);

	if (body.getPosition().x > 1200)
	{
		body.setPosition(-80, body.getPosition().y);
	}
}

void Car::draw(RenderWindow& window)
{
	window.draw(body);
}

RectangleShape& Car::getBody()
{
	return body;
}