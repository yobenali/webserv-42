#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include <dirent.h>
#include "../Includes/Request.hpp"
#include "../Includes/Parsing.hpp"
#include "../Includes/Multiplexing.hpp"
class Response {
    public:
    long unsigned int index;
    std::string uri;
    std::string file_content;
    std::string status_code;
    Response(ServerBlock &cur_server, req &request);
    ~Response();
    std::string check_type();
    std::string file_handler(std::string path);
    void loc_match(std::string uri, ServerBlock &cur_server);
    void GET(ServerBlock &cur_server);
    void uri_fix(std::string &uri);
    void dir_handler(std::string uri, ServerBlock &cur_server);
    void set_autoindex(std::string uri);

    
};

#endif