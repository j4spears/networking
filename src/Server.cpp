#include "Server.h"
#include "Board.h"
#include <sstream>

Server::Server(Board* _board) : board(_board)
{
}

void Server::init()
{
	if (listener == nullptr)
	{
		listener = std::make_unique<sf::TcpListener>();
	}

	if (listener->listen(53000) != sf::Socket::Status::Done)
	{
		std::cout << "Couldn't bind listener to port 530000" << std::endl;
	}
}

void Server::run()
{
	std::thread input_thread([&] {input(); });
	input_thread.detach();

	while (running)
	{
		sf::TcpSocket& c_sock = *connections.emplace_back(std::make_unique<sf::TcpSocket>());

		if (listener->accept(c_sock) != sf::Socket::Status::Done)
		{
			connections.pop_back();
			std::cout << "Connections failed on server side" << std::endl;
			continue;
		}

		std::cout << "Client connected @ " << c_sock.getRemotePort() << std::endl;

		workers.emplace_back([&] {
			listen(c_sock);
			std::cout << "Disconnect detected" << std::endl;
			std::lock_guard<std::mutex> lck(mutex);
			

			for (int i = 0; i < connections.size(); i++)
			{
				if (connections[i]->getRemotePort() == c_sock.getRemotePort())
				{
					connections.erase(std::next(connections.begin(), i));
					break;
				}
			}
		});
	}
}

void Server::listen(sf::TcpSocket& c_socket)
{
	bool continue_recieving = true;

	char data[1028];
	std::size_t recieved;

	while (continue_recieving)
	{
		sf::Socket::Status status = c_socket.receive(data, 1028, recieved);

		if (status == sf::Socket::Status::Disconnected)
		{
			continue_recieving = false;
			std::cout << "Disconnected" << std::endl;
			break;
		}

		if (recieved < 1028) { data[recieved] = '\0'; }

		int originX, originY, destinationX, destinationY;
		std::stringstream stream(data);

		stream >> originX >> originY >> destinationX >> destinationY;

		board->applyMove(originX, originY, destinationX, destinationY);

		relay(data, c_socket);
	}
}

void Server::send(std::string message)
{
	std::lock_guard<std::mutex> lck(mutex);

	for (std::unique_ptr<sf::TcpSocket>& connection : connections)
	{
		connection->send(message.c_str(), message.length());
	}
}

void Server::input()
{
	while (running)
	{
		std::string str;
		std::getline(std::cin, str);
		std::cin.clear();

		std::lock_guard<std::mutex> lck(mutex);
		for (std::unique_ptr<sf::TcpSocket>& connection : connections)
		{
			connection->send(reinterpret_cast<char*>(str.data()), str.length());
		}
	}
}

void Server::relay(std::string buffer, sf::TcpSocket& c_socket)
{
	char* message = reinterpret_cast<char*>(buffer.data());

	std::lock_guard<std::mutex> lck(mutex);

	for (std::unique_ptr<sf::TcpSocket>& connection : connections)
	{
		if (connection->getRemotePort() != c_socket.getRemotePort())
		{
			connection->send(message, buffer.size());
		}
	}
}

