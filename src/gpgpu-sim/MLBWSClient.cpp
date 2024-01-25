#include "MLBWSClient.h"

MLBWSClient* MLBWSClient::clienInstanace = NULL;

MLBWSClient::~MLBWSClient() { close(this->sockfd); }

MLBWSClient::MLBWSClient(const std::string& host, const std::string& port) {
  this->host = host;
  this->port = port;

  // Create a socket
  this->sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    printError("Could not initialize a socket.");
    exit(0);
  }

  // Set up the server address
  this->server = gethostbyname(host.c_str());
  if (server == NULL) {
    printError("Could not get the server host name");
    close(sockfd);
    exit(0);
  }

  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(atoi(port.c_str()));  // Convert string to integer
  memcpy(&serv_addr.sin_addr.s_addr, server->h_addr, server->h_length);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1) {
    printError("Could not connect to the server.");
    close(sockfd);
    exit(0);
  }
}

std::string MLBWSClient::sendPostRequest(std::string postData,
                                         std::string endpoint) {
  //fcntl(sockfd, F_SETFL, O_NONBLOCK);

  std::ostringstream oss;
  oss << "POST " << endpoint << " HTTP/1.1\r\n"
      << "Host: " << this->host << "\r\n"
      << "Content-Type: application/json\r\n"
      << "Content-Length: " << postData.length() << "\r\n\r\n"
      << postData;

  std::string request = oss.str();
  // Send the HTTP POST request
  if (send(this->sockfd, request.c_str(), request.length(), 0) == -1) {
    printError("Could not sent the request.");
    close(sockfd);
    exit(0);
  }

  // Receive and process the response
  char buffer[4096];
  std::string response = "";
  int bytesReceived;
  while ((bytesReceived = recv(sockfd, buffer, sizeof(buffer) - 1, 0)) > 0) {
    buffer[bytesReceived] = '\0';
    response += buffer;
  }
  //fcntl(sockfd, F_SETFL, 0);
  
  return response;
}

void MLBWSClient::printError(const char* message) {
  std::cerr << "Error: " << message << std::endl;
}

MLBWSClient* MLBWSClient::getInstance(const std::string& host, const std::string& port) { 
    if (!clienInstanace) 
        clienInstanace = new MLBWSClient(host, port);
    return clienInstanace;
}
