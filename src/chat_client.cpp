/*
* Chat client.
*/

#include <sys/socket.h>
#include <netinet/in.h>
#include <iostream>

#include "chat_client.hpp"

ChatClient::ChatClient(std::string username)
{
  std::cout << "Client: Constructing chat client for user" << username << std::endl;

  int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

  if (clientSocket == -1)
  {
    std::cout << "Client: Error opening socket.\n";
  }

  // Specify IPv4 address.
  sockaddr_in serverAddress;
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(8080);
  serverAddress.sin_addr.s_addr = INADDR_ANY;

  int connectResult = connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));

  if (connectResult == -1)
  {
    std::cout << "Client: Error connecting to socket.\n";
  }

  // Recieve username prompt.
  char buffer[21] = {0};
  int numBytes = recv(clientSocket, buffer, sizeof(buffer), 0);
}

ChatClient::~ChatClient()
{

}

