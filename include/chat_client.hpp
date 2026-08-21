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

  ///@brief Connect to the server.
  ///@retval true if the server connection was sucessful, false if not.
  bool connectToServer();

  ///@brief Recieve username prompt from server.
  ///@retval Username prompt string.
  std::string promptServerForUsername();

  ///@brief Send username to server.
  ///@param username client username in chat app.
  ///@retval true if name was sent to server successfully, false if not.
  bool sendUsernameToServer(std::string username);

 private:
  int clientSocket;
  sockaddr_in serverAddress;
  std::string username;
};
