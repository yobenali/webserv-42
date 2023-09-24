#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include <dirent.h>
#include <sys/wait.h>
#include "../Includes/Request.hpp"
#include "../Includes/Parsing.hpp"


// #include "../Includes/Multiplexing.hpp"
class Response {
    public:
    long unsigned int index;
    std::string req_line;
    std::string uri;
    std::string cgi_uri;
    std::string fixed_uri;
    std::string location;
    std::string file_content;
    std::string status_code;
    std::string method;
    std::string http_version;
    std::string content_length;
    std::string content_type;
    std::string response_string;
    std::string body;
    std::string file;
    std::string UP_path;
    std::string redirect;
    std::map<std::string, std::string> Header;
    Response(ServerBlock &cur_server, req &request);
    Response();
    ~Response();
    std::string check_type(std::string path);
    void init(ServerBlock &cur_server, req &request);
    void response_generator();
    void content_typeFetch();
    //GET methods
    void GET(ServerBlock &cur_server,req &request);
    void loc_match(std::string uri, ServerBlock &cur_server);
    void uri_fix(std::string &uri, ServerBlock &cur_server);
    void file_handler(std::string path, ServerBlock &cur_server);
    void dir_handler(std::string uri, ServerBlock &cur_server);
    void set_autoindex(std::string uri);
    //POST methods
    void POST(ServerBlock &cur_server);
    void selectUP_location(ServerBlock &cur_server);
    //CGI MEMBERS
    const char **env;
    void initEnv(ServerBlock &cur_server, req &request);
    void execCgi(ServerBlock &cur_server, req &request, std::vector<std::string> &vecEnv);

};

const char **vectorToDptr(std::vector<std::string> &vecEnv);

#endif