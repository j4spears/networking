
#include "Game.h"
#include "Tile.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
 
}

Game::~Game()
{
    
}

bool Game::init()
{
    board = std::make_shared<Board>(window, this);
    board->init();   

    host_button.setString("Host Game");
    host_button.setCharacterSize(80);
    host_button.setPosition(sf::Vector2f(window.getSize().x - 475, 250));

    join_button.setString("Join Game");
    join_button.setCharacterSize(80);
    join_button.setPosition(sf::Vector2f(window.getSize().x - 450, 450));

    return true;
}

void Game::update(float dt)
{

}

void Game::render()
{
    board->render();   
    window.draw(host_button);
    window.draw(join_button);
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    board->mouseButtonPressed(event);

    if (game_state == MENU)
    {
        if (host_button.getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            game_state = GAME;
            std::cout << "Creating server..." << std::endl;
            server = std::make_unique<Server>(board.get());
            server->init();
            server_thread = std::thread([&] { server->run(); });
            server_thread.detach();
        }
        else if (join_button.getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            game_state = GAME;
            std::cout << "Attempting to connect to server..." << std::endl;
            client = std::make_unique<Client>(board.get());
            client->connect();
            client_thread = std::thread([&] { client->run(); });
            client_thread.detach();

        }
    }
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
    board->mouseButtonReleased(event);    
}

void Game::keyPressed(const sf::Event::KeyPressed* event)
{

}

void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

void Game::mouseMoved(const sf::Event::MouseMoved* event)
{
    board->mouseMoved(event);
}

void Game::sendMove(std::string message)
{
    if (game_state == GAME)
    {
        if (server != nullptr)
        {
            server->send(message);
        }
        else if (client != nullptr)
        {
            client->send(message);
        }
    }
}

void Game::receiveMove(std::string message)
{
    std::stringstream stream(message);

    int originX, originY, destinationX, destinationY;

    stream >> originX >> originY >> destinationX >> destinationY;

    int xDifference = destinationX - originX;
    int yDifference = destinationY - originY;

    board->applyMove( originX, originY, destinationX, destinationY );
}




