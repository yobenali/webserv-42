#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include "../Includes/Request.hpp"
#include "../Includes/Parsing.hpp"
#include "../Includes/Multiplexing.hpp"

class Response {
    public:
    std::string uri;
    std::string file_content;
    std::string status_code;
    Response(ServerBlock &cur_server, req &request);
    ~Response();
    void GET(ServerBlock &cur_server);
    std::string check_type();
    std::string file_handler(std::string path);
    std::string dir_handler(std::string uri);

    
};

#endif