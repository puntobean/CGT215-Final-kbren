#pragma once

#include <SFML/Graphics.hpp>

using namespace sf;

class Car
{
private:
	RectangleShape body;
	float speed;

public:
	Car(float x, float y, float speed);

	void update();

	void draw(RenderWindow& window);

	RectangleShape& getBody();
};