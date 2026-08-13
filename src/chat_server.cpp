/*
* Chat server for connecting two clients.
*/

#include <sys/socket.h>
#include <netinet/in.h>
#include <iostream>

#include "chat_server.hpp"

ChatServer::ChatServer()
{
  std::cout << "Constructing chat server.\n";
  numClients = 0;
  // Create socket.
  serverSocket = socket(AF_INET, SOCK_STREAM, 0);

  if (serverSocket == -1)
  {
    std::cout << "Server: Error opening socket.\n";
  }

  // Specifies the IP address.
  sockaddr_in serverAddress;
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(8080);
  serverAddress.sin_addr.s_addr = INADDR_ANY;

  // Binds socket.
  int result = bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));
  
  if (serverSocket == -1)
  {
    std::cout << "Server: Error binding socket.\n";
  }

  // Listen to the assigned socket.
  int listenResult = listen(serverSocket, 5);

  if (listenResult == -1)
  {
    std::cout << "Server: Error listening to assigned socket";
  }
}

bool ChatServer::acceptClients()
{
  int clientSocket = accept(serverSocket, nullptr, nullptr);

  if (clientSocket != -1)
  {
    std::cout << "Server: Error accepting client connection";
    return false;
  }

  return promptForClientName(clientSocket);
}

bool ChatServer::promptForClientName(int clientSocket)
{
  // Get name from client.
  std::string namePrompt = "Enter Name (Max chars = 20): ";
  int numBytes = send(clientSocket, namePrompt.c_str(), sizeof(namePrompt), 0);

  if (numBytes == -1)
  {
    std::cout << "Server: Error prompting client for name";
    return false;
  }

  // Recieve data.
  char buffer[21] = {0};
  numBytes = recv(clientSocket, buffer, sizeof(buffer), 0);

  if (numBytes == -1)
  {
    std::cout << "Server: Error receiving client name";
    return false;
  }

  clientsMap.insert({clientSocket, buffer});

  return true;
}


ChatServer::~ChatServer()
{
}
