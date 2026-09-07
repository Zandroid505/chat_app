/*
* Chat client.
*/

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#include <iostream>

#include "chat_client.hpp"

ChatClient::ChatClient()
{
  std::cout << "Client: Constructing chat client.\n";

  clientSocket = socket(AF_INET, SOCK_STREAM, 0);

  if (clientSocket == -1)
  {
    std::cout << "Client: Error opening socket.\n";
  }

  // Specify IPv4 address.
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(8080);
  serverAddress.sin_addr.s_addr = INADDR_ANY;
}

ChatClient::~ChatClient()
{
  std::cout << "Client: Client going down\n";
  close(clientSocket);
}

bool ChatClient::connectToServer()
{
  int connectResult = connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));

  if (connectResult == -1)
  {
    std::cout << "Client: Error connecting to server.\n";
    return false;
  }

  return true;
}

std::string ChatClient::promptServerForUsername()
{
  // Recieve username prompt.
  char buffer[30] = {0};
  int numBytes = recv(clientSocket, buffer, sizeof(buffer), 0);

  if (numBytes == -1)
  {
    std::cout << "Client: Error receiving username prompt from server\n";
    return "";
  }
  else if (numBytes == 0)
  {
    std::cout << "Client: Recieved 0 bytes from the server when expecting more\n";
    return "";
  }

  return buffer;
}

bool ChatClient::sendUsernameToServer(std::string username)
{
  int numBytes = send(clientSocket, username.c_str(), sizeof(username), 0);

  if (numBytes == -1)
  {
    std::cout << "Client: Error sending username to server.\n";
    return false;
  }
  else if (numBytes == 0)
  {
    std::cout << "Client: Sent 0 bytes when expecting to send the username.\n";
    return false;
  }

  return true;
}
