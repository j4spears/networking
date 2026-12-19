#include "Client.h"
#include "Board.h"
#include <sstream>

Client::Client(Board* _board) : board(_board)
{
}

void Client::connect()
{
	if (socket == nullptr)
	{
		socket = std::make_unique<sf::TcpSocket>();
	}

	if (socket->connect(*sf::IpAddress::fromString("127.0.0.1"), 53000) == sf::Socket::Status::Done)
	{
		std::cout << "You're connected!" << std::endl;
		board->assignAsGuest();
		connected = true;
	}
	else
	{
		std::cout << "failed to conect to 127.0.0.1::53000" << std::endl;
	}
}

void Client::input()
{
	while (running)
	{
		std::string str;
		std::getline(std::cin, str);
		std::cin.clear();

		if (connected)
		{
			socket->send(reinterpret_cast<char*>(str.data()), str.length());
		}
	}
}

void Client::run()
{
	running = true;
	std::thread input_thread([&] {input(); });
	input_thread.detach();

	char static_buffer[1028];
	while (running)
	{
		std::size_t recieved;
		sf::Socket::Status status = socket->receive(static_buffer, 1028, recieved);

		if (status == sf::Socket::Status::Disconnected)
		{
			connected = false;
			std::cout << "Clean disconnection" << std::endl;
			socket->disconnect();
			break;
		}
		else
		{
			if (recieved < 1028) static_buffer[recieved] = '\0';
			std::cout << static_buffer << std::endl;

			int originX, originY, destinationX, destinationY;

			std::stringstream stream(static_buffer);

			stream >> originX >> originY >> destinationX >> destinationY;

			board->applyMove(originX, originY, destinationX, destinationY);
		}
	}
}

void Client::send(std::string message)
{
	socket->send(message.c_str(), message.length());
}
