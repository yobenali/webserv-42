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
    const char **env;
    std::map<std::string, std::string> Header;
    std::string uri;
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
    std::string MIME_type;
    std::string MIME_type_init;
    std::string cgi_fixed_uri;
    std::string cgi_uri;
    std::string Client_Name;
    int body_length;
    int cgi_flag;
    std::map<std::string, std::string> _Header;
    Response(ServerBlock &cur_server, req &request);
    Response();
    ~Response();
    std::string check_type(std::string path);
    int loc_fix(ServerBlock &cur_server);
    void Error_BODY_GEN();
    void init(ServerBlock &cur_server, req &request);
    void response_generator();
    void content_typeFetch();
    int size_check(ServerBlock &cur_server, req &request);
    //GET methods
    void GET(ServerBlock &cur_server, req &request);
    void loc_match(std::string uri, ServerBlock &cur_server);
    void uri_fix(std::string &uri, ServerBlock &cur_server);
    void file_handler(std::string path, ServerBlock &cur_server);
    void dir_handler(std::string uri, ServerBlock &cur_server);
    void set_autoindex(std::string uri);
    int check_Method(ServerBlock &cur_server, req &request);
    //POST methods
    void POST(ServerBlock &cur_server, req &request);
    void selectUP_location(ServerBlock &cur_server);
    void File_append();
    void reverse_MIME_lookup();
    std::string NameGEN();
    //DELETE methods
    void DELETE(ServerBlock &cur_server, req &request);
    //CGI methods
    void initEnv(ServerBlock &cur_server, req &request);
    void execCgi(ServerBlock &cur_server, req &request, std::vector<std::string> &vecEnv);






};

const char **vectorToDptr(std::vector<std::string> &vecEnv);

#endif