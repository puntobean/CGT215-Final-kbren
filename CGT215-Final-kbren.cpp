#include <SFML/Graphics.hpp>
#include "Car.h"
#include <vector>

using namespace sf;
using namespace std;


int main()
{
	//set window settings
	const int windowWidth = 800;
	const int windowHeight = 600;
	const int tileSize = 50;

	//create window
	RenderWindow window(VideoMode(windowWidth, windowHeight), "Frogger");

	//create frog
	RectangleShape frog(Vector2f(tileSize, tileSize));
	frog.setFillColor(Color::Green);

	//starting pos
	frog.setPosition(windowWidth / 2 - tileSize / 2, windowHeight - tileSize);

	//create cars
	vector<Car> cars;

	cars.push_back(Car(0, 100, .1f));
	cars.push_back(Car(300, 200, .2f));
	cars.push_back(Car(100, 300, .15f));

	//game loop
	while (window.isOpen())
	{
		Event event;

		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
				window.close();

			//prevents frog from moving multiple tiles for one key press
			if (event.type == Event::KeyPressed)
			{
				if (event.key.code == Keyboard::W)
				{
					frog.move(0, -tileSize);
				}
				else if (event.key.code == Keyboard::S)
				{
					frog.move(0, tileSize);
				}
				else if (event.key.code == Keyboard::A)
				{
					frog.move(-tileSize, 0);
				}
				else if (event.key.code == Keyboard::D)
				{
					frog.move(tileSize, 0);
				}
			}
		}

		//update cars
		for (auto& car : cars)
		{
			car.update();
		}

		//boundaries
		if (frog.getPosition().x < 0)
		{
			frog.setPosition(0, frog.getPosition().y);
		}

		if (frog.getPosition().x > windowWidth - tileSize)
		{
			frog.setPosition(windowWidth - tileSize, frog.getPosition().y);
		}

		if (frog.getPosition().y < 0)
		{
			frog.setPosition(frog.getPosition().x, 0);
		}

		if (frog.getPosition().y > windowHeight - tileSize)
		{
			frog.setPosition(frog.getPosition().x, windowHeight - tileSize);
		}

		//draw the window
		window.clear(Color::Black);
		
		//draw cars
		for (auto& car : cars)
		{
			car.draw(window);
		}

		//draw frog
		frog.setOutlineThickness(2);
		frog.setOutlineColor(Color::White);
		window.draw(frog);
		window.display();
	}

	return 0;
}