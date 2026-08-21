/*
 * Chat server for connecting two clients.
 */

#include "chat_server.hpp"

#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <iostream>

ChatServer::ChatServer()
{
  numClients = 0;

  std::cout << "Server: Constructing chat server.\n";

  serverSocket = socket(AF_INET, SOCK_STREAM, 0);

  if (serverSocket == -1)
  {
    std::cout << "Server: Error opening socket.\n";
  }

  // Specifies the IP address.
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(8080);
  serverAddress.sin_addr.s_addr = INADDR_ANY;

  // Binds socket.
  int bindResult = bind(serverSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress));

  if (bindResult == -1)
  {
    std::cout << "Server: Error binding socket.\n";
  }

  // Listen to the assigned socket.
  int listenResult = listen(serverSocket, 5);

  if (listenResult == -1)
  {
    std::cout << "Server: Error listening to assigned socket\n";
  }
}

ChatServer::~ChatServer()
{
  std::cout << "Server: Server going down\n";
  close(serverSocket);
}

void ChatServer::acceptClients()
{
  int clientSocket = accept(serverSocket, nullptr, nullptr);

  if (clientSocket == -1)
  {
    std::cout << "Server: Error accepting client connection\n";
  }

  std::string client = promptForClientName(clientSocket);

  if (!client.empty())
  {
    clientsMap.insert({clientSocket, client});
    std::cout << client << " has joined the chat";
  }
}

std::string ChatServer::promptForClientName(int clientSocket)
{
  // Get name from client.
  std::string namePrompt = "Enter Name (Max chars = 20): ";
  int numBytes = send(clientSocket, namePrompt.c_str(), sizeof(namePrompt), 0);

  if (numBytes == -1)
  {
    std::cout << "Server: Error prompting client for name\n";
    return "";
  }
  else if (numBytes == 0)
  {
    std::cout << "Server: Sent 0 bytes when expecting to send username prompt";
    return "";
  }

  // Recieve username.
  char buffer[21] = {0};
  numBytes = recv(clientSocket, buffer, sizeof(buffer), 0);

  if (numBytes == -1)
  {
    std::cout << "Server: Error receiving client name\n";
    return "";
  }
  else if (numBytes == 0)
  {
    std::cout << "Server: Recieved 0 bytes from the client when expecting a username";
    return "";
  }

  return buffer;
}
