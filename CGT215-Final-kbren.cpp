#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <SFML/Audio.hpp>

#include "Car.h"
#include "Log.h"
#include "Lizard.h"

using namespace sf;
using namespace std;


int main()
{
	//set window settings
	const int windowWidth = 1200;
	const int windowHeight = 1000;
	const int tileSize = 50;

	//create window
	RenderWindow window(VideoMode(windowWidth, windowHeight), "Frogger");
	window.setFramerateLimit(60);

	//seed random number generator
	srand(static_cast<unsigned>(time(nullptr)));

	//create frog
	Texture frogTexture;

	if(!frogTexture.loadFromFile("assets/frog_icon.png"))
	{
		cout << "Error loading frog texture" << endl;
	}

	Sprite frog;
	frog.setTexture(frogTexture);

	Vector2u imageSize = frogTexture.getSize();
	frog.setScale(static_cast<float>(tileSize) / imageSize.x, static_cast<float>(tileSize) / imageSize.y);

	//create zones
	RectangleShape startZone(Vector2f(windowWidth, 50));
	startZone.setFillColor(Color::Green);
	startZone.setPosition(0, windowHeight - 50);

	RectangleShape safeZone(Vector2f(windowWidth, 50));
	safeZone.setFillColor(Color::Green);
	safeZone.setPosition(0, 450);

	RectangleShape river(Vector2f(windowWidth, 350));
	river.setFillColor(Color::Blue);
	river.setPosition(0, 100);

	//store variables for start pos
	const float startX = windowWidth / 2 - tileSize / 2;
	const float startY = windowHeight - tileSize;

	//starting pos
	frog.setPosition(startX, startY);

	//create cars
	vector<Car> cars;
	cars.push_back(Car(rand() % 1200, 500, (rand() % 3 + 1) * 0.75f));

	cars.push_back(Car(rand() % 1200, 575, (rand() % 3 + 1) * 0.75f));

	cars.push_back(Car(rand() % 1200, 650, (rand() % 3 + 1) * 0.75f));

	cars.push_back(Car(rand() % 1200, 725, (rand() % 3 + 1) * 0.75f));

	cars.push_back(Car(rand() % 1200, 800, (rand() % 3 + 1) * 0.75f));

	cars.push_back(Car(rand() % 1200, 875, (rand() % 3 + 1) * 0.75f));

	//create logs
	vector<Log> logs;

	logs.push_back(Log(rand() % 1200, 100, (rand() % 3 + 1) * 0.5f));

	logs.push_back(Log(rand() % 1200, 175, (rand() % 3 + 1) * 0.5f));

	logs.push_back(Log(rand() % 1200, 250, (rand() % 3 + 1) * 0.5f));

	logs.push_back(Log(rand() % 1200, 325, (rand() % 3 + 1) * 0.5f));

	logs.push_back(Log(rand() % 1200, 400, (rand() % 3 + 1) * 0.5f));

	//creating lizard
	Lizard lizard;

	int currentLizardLog = rand() % logs.size();

	float lizardOffset = 20.f;
	bool movingRight = true;
	float hopSpeed = .5f;

	RectangleShape& currentLog = logs[currentLizardLog].getBody();
	lizard.setPosition(currentLog.getPosition().x + 20, currentLog.getPosition().y + 10);

	//win variable
	bool playerWon = false;

	//timer setup
	Clock gameTimer;
	const int maxTime = 60;

	//lizard move timer
	Clock lizardClock;

	//load font and create victory message
	Font font;
	if (!font.loadFromFile("assets/arial.ttf"))
	{
		cout << "Error loading font" << endl;
	}

	Text winText;
	winText.setFont(font);
	winText.setString("You Win!");
	winText.setCharacterSize(60);
	winText.setFillColor(Color::Yellow);
	winText.setPosition(250, 250);

	//display timer setup
	Text timerText;
	timerText.setFont(font);
	timerText.setCharacterSize(30);
	timerText.setFillColor(Color::White);
	timerText.setPosition(10, 10);

	//bgm
	Music backgroundMusic;
	if (!backgroundMusic.openFromFile("assets/frogger_bgm.ogg"))
	{
		std::cout << "Could not load music\n";
	}
	else
	{
		backgroundMusic.setLoop(true);
		backgroundMusic.play();
	}

	//hop sound effect
	SoundBuffer hopBuffer;
	if (!hopBuffer.loadFromFile("assets/hop.ogg"))
	{
		cout << "Could not load hop sound\n";
	}

	Sound hopSound;
	hopSound.setBuffer(hopBuffer);
	hopSound.setVolume(50.f);

	//game loop
	while (window.isOpen())
	{
		Event event;

		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
				window.close();

			//prevents frog from moving multiple tiles for one key press
			if (!playerWon && event.type == Event::KeyPressed)
			{
				if (event.key.code == Keyboard::W)
				{
					frog.move(0, -tileSize);
					hopSound.play();
				}
				else if (event.key.code == Keyboard::S)
				{
					frog.move(0, tileSize);
					hopSound.play();
				}
				else if (event.key.code == Keyboard::A)
				{
					frog.move(-tileSize, 0);
					hopSound.play();
				}
				else if (event.key.code == Keyboard::D)
				{
					frog.move(tileSize, 0);
					hopSound.play();
				}
			}
		}

		//update cars
		for (auto& car : cars)
		{
			car.update();
		}

		//update logs
		for (auto& log : logs)
		{
			log.update();
		}

		//move lizard
		if (lizardClock.getElapsedTime().asSeconds() >= 5.f)
		{
			currentLizardLog = rand() % logs.size();

			lizardOffset = 20.f;
			movingRight = true;	

			lizardClock.restart();
		}

		RectangleShape& currentLogBounds = logs[currentLizardLog].getBody();
		if (movingRight)
		{
			lizardOffset += hopSpeed;
		}
		else
		{
			lizardOffset -= hopSpeed;
		}

		float maxOffset = currentLog.getSize().x - lizard.getBody().getGlobalBounds().width;

		if (lizardOffset >= maxOffset)
		{
			movingRight = false;
		}
		else if (lizardOffset <= 0)
		{
			movingRight = true;
		}

		lizard.setPosition(currentLog.getPosition().x + lizardOffset,currentLog.getPosition().y + 10);

		//car collision detection
		for (auto& car : cars)
		{
			if (frog.getGlobalBounds().intersects(car.getBody().getGlobalBounds()))
			{
				frog.setPosition(startX, startY);
			}
		}

		//lizard collision
		if (frog.getGlobalBounds().intersects(lizard.getBody().getGlobalBounds()))
		{
			frog.setPosition(startX,startY);
		}

		//river collision detection
		bool onLog = false;

		for (auto& log: logs)
		{
			if (frog.getGlobalBounds().intersects(log.getBody().getGlobalBounds()))
			{
				onLog = true;
			}
		}

		bool inRiver = (frog.getPosition().y) >= 50 && (frog.getPosition().y) <= 400;

		if (inRiver && !onLog)
		{
			frog.setPosition(startX, startY);
		}

		//check for win condition
		if (frog.getPosition().y <= 0)
		{
			playerWon = true;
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

		//check for time limit
		int timeRemaining = maxTime - static_cast<int>(gameTimer.getElapsedTime().asSeconds());

		//update timer text
		timerText.setString(
			"Time: " + to_string(timeRemaining));

		//handle time limit reached
		if (timeRemaining <= 0)
		{
			frog.setPosition(startX, startY);
			gameTimer.restart();
		}

		//draw the window
		window.clear(Color::Black);

		//draw background zones
		window.draw(river);
		window.draw(startZone);
		window.draw(safeZone);
		
		//draw cars
		for (auto& car : cars)
		{
			car.draw(window);
		}

		//draw logs
		for (auto& log : logs)
		{
			log.draw(window);
		}

		//draw lizard
		lizard.draw(window);

		//draw frog
		window.draw(frog);

		//draw win message
		if (playerWon)
		{
			window.draw(winText);
		}

		window.draw(timerText);

		window.display();

	}
	return 0;
}