#ifndef REQUEST_HPP
#define REQUEST_HPP

#include <iostream>
#include <string>
#include <sstream>
#include <sys/types.h>
#include <sys/stat.h>
#include <map>
#include "../Includes/Parsing.hpp"
// #include "../Includes/Multiplexing.hpp"

enum {
    DONE = 1,
    BODY_READ = 2,
};


class ClientBlock;

class req {
    public:
        // std::istringstream *iss_ptr;
        req();
        void init(ServerBlock &cur_server, ClientBlock &client);
        ~req();
        std::map<std::string, std::string> Header;
        void status_error(std::string str);
        void request_line(std::string line, ServerBlock &cur_server, ClientBlock &client);
        void contentFill(std::string req_line, ServerBlock &cur_server);
        void fillMap(std::string str, ServerBlock &cur_server, ClientBlock &client);
        void parse_uri();
        void contentCheck(ServerBlock &cur_server);
		void buffer_append(ClientBlock &client, ServerBlock &cur_server);
        std::string _NameGEN();
        // void GET(ServerBlock &cur_server);
        // std::string check_type();
        // std::string file_handler(std::string path);
        // std::string dir_handler(std::string uri);
        // void POST();
        // void DELETE();
        int flag;
        unsigned long temp_lenght;
        std::string buffers;
        std::string method;
        std::string body;
        std::string http_version;
        std::string uri;
        std::string status_code;
        std::string ALLOWED_CHARS;
        std::string location;
        std::string resource;
        std::string query;
        std::string fragment;
        std::string file_content;
        std::string req_line;
        std::string Client_Name;
};

#endif