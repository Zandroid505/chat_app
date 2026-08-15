/*
 * Chat server for connecting two clients.
 */

#include <netinet/in.h>

#include <string>
#include <map>

class ChatServer
{
 public:

  ///@brief Starts chat server.
  ChatServer();
  ///@brief Ends chat server.
  ~ChatServer();

  ///@brief Accept new connections from clients.
  bool acceptClients();

  ///@brief Accept messages from clients.
  bool acceptMessages();

 private:
  ///@brief Send message from Chat App to clients.
  bool sendChatAppMessage();

  ///@brief Send message from client to other clients.
  bool sendClientMessage();

  ///@brief Send message to client asking for name to store.
  bool promptForClientName(int clientSocket);

  int serverSocket;
  sockaddr_in serverAddress;
  int numClients;
  std::string ipAddress;
  // Key: Client Socket, Value: Username.
  std::map<int, std::string> clientsMap;



};
