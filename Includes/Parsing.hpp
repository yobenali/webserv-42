#ifndef PARSING_HPP
# define PARSING_HPP

#include <cstring>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdio>
#include <stdlib.h> 
#include <netdb.h>
#include <fcntl.h>
#include <algorithm>

class LocationBlock {
public:
    bool autoindex;
    unsigned long clientMsize;
    std::string path;
    std::string index;
    std::string root;
    std::string cgi_path;
    std::string upload_path;
    std::string redirect_path;
    std::vector<std::string> methods;
    std::vector<std::string> cgi_exec;
    LocationBlock() {};
    LocationBlock(const LocationBlock &obj);
    LocationBlock &operator=(const LocationBlock &obj);
    ~LocationBlock() {};
};

class ServerBlock {
public:
    int sockfd;
    int listen_ports;
    int flag;
    unsigned long int loc_size;
    std::string port;
    std::string server_name;
    std::string host;
    std::string error_path;
    std::vector<int> error_page;
    std::vector<LocationBlock> locations;

    ServerBlock() {};
    ServerBlock(const ServerBlock &obj);
    ServerBlock &operator=(const ServerBlock &obj);
    ~ServerBlock() {};
    void	Location_parsing(std::vector<std::string> &tmpS, ServerBlock &cur_server, LocationBlock &cur_location);
};

class Servers {
public:
    int index_server;
    std::vector<ServerBlock> server_list;

    Servers() {};
    Servers(const Servers &obj);
    Servers &operator=(const Servers &obj);
    ~Servers() {};

    void	Server_parsing(std::vector<std::string> &tmpV, Servers &server, ServerBlock &cur_server);
    std::vector<ServerBlock> getServers(void) const;
};


int	CheckFile(char** av);
void CheckMethods(std::vector<std::string> &methods);
void CheckCgi(std::vector<std::string> &tmpV);
void CheckPages(std::vector<std::string> &tmp);

#endif