#include <SFML/Graphics.hpp>

using namespace sf;


int main()
{
	RenderWindow window(VideoMode(800, 600), "Frogger");
	RectangleShape frog(Vector2f(40.f, 40.f));

	frog.setFillColor(Color::Green);

	while (window.isOpen())
	{
		Event event;

		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
				window.close();
		}

		window.clear(Color::Black);
		window.draw(frog);
		window.display();
	}

	return 0;
}