#include "chat_server.hpp"

int main()
{
  ChatServer *server = new ChatServer();

  server->acceptClients();

}
