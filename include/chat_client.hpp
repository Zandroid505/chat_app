/*
 * Chat client.
 */

#include <netinet/in.h>

#include <string>

class ChatClient
{
 public:
  ChatClient();
  ~ChatClient();

  bool connectToServer();
  std::string promptServerForUsername();
 private:
  int clientSocket;
  sockaddr_in serverAddress;
  std::string username;
};
