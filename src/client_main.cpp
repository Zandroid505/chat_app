#include <iostream>

#include "chat_client.hpp"

int main()
{
  std::string serverMessage;
  std::string username;

  ChatClient *client = new ChatClient();

  client->connectToServer();

  serverMessage = client->promptServerForUsername();
  
  if (serverMessage.empty())
  {
    return -1;
  }

  std::cout << serverMessage;
  std::cin >> username;

  client->sendUsernameToServer(username);

  return 0;
}
