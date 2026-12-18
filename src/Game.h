
#pragma once

#include <SFML/Graphics.hpp>
#include "Board.h"
#include "Server.h"
#include "Client.h"

class Game
{
 public:
	Game(sf::RenderWindow& window);
	~Game();
	bool init();
	void update(float dt);
	void render();
	void mouseButtonPressed(const sf::Event::MouseButtonPressed* event);
	void mouseButtonReleased(const sf::Event::MouseButtonReleased* event);
	void keyPressed(const sf::Event::KeyPressed* event);
	void keyReleased(const sf::Event::KeyReleased* event);
	void mouseMoved(const sf::Event::MouseMoved* event);

	void sendMove(std::string message);
	void receiveMove(std::string message);

 private:
	sf::RenderWindow& window;

	std::unique_ptr<Server> server;
	std::unique_ptr<Client> client;
	std::thread server_thread;
	std::thread client_thread;

	std::shared_ptr<Board> board;

	sf::Font font{ "../Data/Fonts/OpenSans-Bold.ttf" };
	sf::Text host_button{font};
	sf::Text join_button{font};

	enum GAME_STATES {
		MENU,
		GAME
	};

	GAME_STATES game_state = MENU;
};

