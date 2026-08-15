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
  bool sendUsernameToServer(std::string username);
 private:
  int clientSocket;
  sockaddr_in serverAddress;
  std::string username;
};
