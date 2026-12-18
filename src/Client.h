#pragma once
#include <SFML/Network.hpp>
#include <iostream>
#include <thread>
#include <atomic>

class Board;

class Client
{
public:
	Client(Board* _board);
	void connect();
	void input();
	void run();
	void send(std::string message);
	std::atomic<bool> running = false;
	std::atomic<bool> connected = false;

private:
	std::unique_ptr<sf::TcpSocket> socket;
	Board* board;
};
