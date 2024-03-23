#ifndef MLBWS_CLIENT_H
#define MLBWS_CLIENT_H

#include <iostream>
#include <sstream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <cstring> // For memset and memcpy
#include <cstdlib> // For atoi
#include <unistd.h> // For close()
#include <fcntl.h> // For non-blocking sockets

class MLBWSClient{
    private:
    static MLBWSClient* clienInstanace;
    std::string host;
    std::string port;
    std::ostringstream out_string;
    int sockfd;
    struct hostent* server;

    MLBWSClient(const std::string& host, const std::string& port);
    void printError(const char* message);
    ~MLBWSClient();

    public:
    static MLBWSClient* getInstance(const std::string& host, const std::string& port);
    std::string sendPostRequest(std::string postData, std::string endpoint = "/predict");

};

#endif // MLBWS_CLIENT_H