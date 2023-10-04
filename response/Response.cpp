/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Response.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/10 04:45:48 by omi               #+#    #+#             */
/*   Updated: 2023/10/04 19:51:39 by OMI              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/Response.hpp"
#include "../Includes/Parsing.hpp"
#include "../Includes/Multiplexing.hpp"
#include "../Includes/Request.hpp"

Response::Response(){
}


const char **vectorToDptr(std::vector<std::string> &vecEnv)
{
    const char **ptr = new const char *[vecEnv.size() + 1];
    for (long unsigned int i = 0; i < vecEnv.size(); i++)
        ptr[i] = vecEnv[i].c_str();
    ptr[vecEnv.size()] = NULL;
    return (ptr);
}

void Response::execCgi(ServerBlock &cur_server, req &request, std::vector<std::string> &vecEnv)
{
    pid_t pid;
    std::string cgi_path;
    std::string res_line;
    int fd_in, fd_out;
    FILE* inFile = fopen(request.Client_Name.c_str(), "r");
    FILE* outFile = tmpfile();

    if (inFile == NULL || outFile == NULL)
    {
        if (inFile == NULL)
            fclose(inFile);
        if (outFile == NULL)
            fclose(outFile);
        this->status_code = "500 Internal Server Error\r\n";
        return ;
    }
    this->env = vectorToDptr(vecEnv);
    fd_in = fileno(inFile);
    fd_out = fileno(outFile);
   
    pid = fork();
    lseek(fd_in, 0, SEEK_SET);
   
    if (pid == -1)
    {
        std::cerr << "Fork() Failed Error : " << std::endl;
        this->status_code = "500 Internal Server Error\r\n";
        return ;
    }
    else if (pid == 0)
    {
        if (dup2(fd_out, STDOUT_FILENO) == -1)
        {
            std::cerr << "dup2() Failed Error : " << std::endl;
            // write(fd_out, "500\r\n", 6);
        }
        if (dup2(fd_in, STDIN_FILENO) == -1)
        {
            std::cerr << "dup2() Failed Error : " << std::endl;
            // write(fd_out, "500\r\n", 6);
        }
        if (strrchr(request.uri.c_str(), '.') == NULL)
            cgi_path = "";
        if (!strcmp(strrchr(cur_server.locations[this->index].cgi_path.c_str(), '/') + 1, "php-cgi"))
            cgi_path = this->cgi_uri + request.uri;
        char * const argv[3] = {
            (char *) cur_server.locations[this->index].cgi_path.c_str(),
            (char *) cgi_path.c_str(),
            NULL
        };
        if (execve(cur_server.locations[this->index].cgi_path.c_str(), argv, (char * const *)env) == -1)
        {
            std::cerr << "execve() Failed Error : " << std::endl;
            perror("Error :");
            // write(fd_out, "500\r\n", 6);
            return ;
        }
    }
    else {
        char buff[1000];
        waitpid(-1, NULL, 0);
        lseek(fd_out, 0, SEEK_SET);
        while (1)
        {
            memset(&buff, 0, sizeof(buff));
            if (read(fd_out, buff, sizeof(buff) - 1) <= 0)
                break;
            res_line.append(buff);
        }
    }
    close(fd_in);
    close(fd_out);
    fclose(inFile);
    fclose(outFile);
    delete [] env;
    // if (pid == 0)
    //    exit(10);
    std::stringstream tmp(res_line);
    std::string line;
    size_t len;
    if (std::getline(tmp, line))
    {
        if (line.find("Content-type:") != std::string::npos)
        {
            len = line.size();
            res_line.erase(0, len);
        }
    }
    this->file = res_line;
    std::ostringstream cgi_file_len;
    cgi_file_len << this->file.length();
    this->status_code = "200 OK\r\n";
    this->content_type = "text/html";
    this->content_length = cgi_file_len.str();
    this->cgi_flag = 1;
    response_generator();
}

void Response::initEnv(ServerBlock &cur_server, req &request)
{   
    this->cgi_flag = 0;
    std::vector<std::string> vecEnv;
    if (request.Header.find("Accept") != request.Header.end())
        vecEnv.push_back(std::string("HTTP_ACCEPT=") + request.Header["Accept"]);
    vecEnv.push_back(std::string("SCRIPT_NAME=") + cur_server.locations[this->index].cgi_path);
    vecEnv.push_back(std::string("SCRIPT_FILENAME=") + cur_server.locations[this->index].root + request.uri);
    vecEnv.push_back(std::string("PATH_TRANSLATED=") + this->cgi_uri + request.uri);
    vecEnv.push_back(std::string("PATH_INFO=") + cur_server.locations[this->index].root + request.uri);
    vecEnv.push_back(std::string("QUERY_STRING=") + request.query);
    if (request.Header.find("Content-Type") != request.Header.end())
        vecEnv.push_back(std::string("CONTENT-TYPE=") + request.Header["Content-Type"]);
    if (request.Header.find("Content-lenght") != request.Header.end())
        vecEnv.push_back(std::string("CONTENT_LENGTH=") + request.Header["Content-Length"]);   
    vecEnv.push_back(std::string("REDIRECT_STATUS=200"));
    vecEnv.push_back(std::string("REQUEST_METHOD=") + request.method);
    vecEnv.push_back(std::string("SERVER_PORT=") + cur_server.port);
    if (request.Header.find("Host") != request.Header.end())
        vecEnv.push_back(std::string("SERVER_NAME=") + request.Header["Host"]);
    execCgi(cur_server, request, vecEnv);
}

void Response::init(ServerBlock &cur_server, req&request){
    if(method == "GET"){
        GET(cur_server, request);
    }
    else if(method == "POST") {
        POST(cur_server, request);
    }
    else if(method == "DELETE") {
        DELETE(cur_server, request);
    }
    else{
        this->status_code = "405 Method Not Allowed\r\n";
        response_generator();
    }
            
}

void Response::Error_BODY_GEN() {
    std::map<std::string, std::string> errorFiles;

    errorFiles["400 Bad Request\r\n"] = "errors/400.html";
    errorFiles["204 No Content\r\n"] = "errors/204.html";
    errorFiles["201 Created\r\n"] = "errors/201.html";
    errorFiles["404 Not Found\r\n"] = "errors/404.html";
    errorFiles["405 Method Not Allowed\r\n"] = "errors/405.html";
    errorFiles["413 Request Entity Too Large\r\n"] = "errors/413.html";
    errorFiles["500 Internal Server Error\r\n"] = "errors/500.html";
    errorFiles["501 Not Implemented\r\n"] = "errors/501.html";
    errorFiles["505 HTTP Version Not Supported\r\n"] = "errors/505.html";

    std::map<std::string, std::string>::iterator it = errorFiles.find(this->status_code);

    if (it != errorFiles.end()) {
        const std::string& errorFilePath = it->second;

        std::ifstream myfile(errorFilePath.c_str());
        if (myfile.is_open()) {
            std::ostringstream oss;
            oss << myfile.rdbuf();
            this->file += oss.str();

            myfile.seekg(0, std::ios::end);
            std::streampos file_size = myfile.tellg();
            myfile.seekg(0, std::ios::beg);

            std::ostringstream content_length_header;
            content_length_header << file_size;
            this->content_length = content_length_header.str();
            this->content_type = "text/html";

            myfile.close();
        }
        
    }
}


Response::Response(ServerBlock &cur_server, req &request){
    this->uri = request.uri;
    this->Header = request.Header;
    this->status_code = request.status_code;
    this->http_version = request.http_version;
    this->method = request.method;
    this->body = request.body;
    this->_Header = request.Header;
    this->Client_Name = request.Client_Name;
    this->body_length = request.temp_lenght;
    init(cur_server, request);

}

void Response::uri_fix(std::string &uri, ServerBlock &cur_server){
    (void)uri;
    this->fixed_uri = "";
    this->uri.erase(0, 1);

   
    this->cgi_uri = cur_server.locations[this->index].root;
    this->cgi_fixed_uri = cur_server.locations[this->index].root + '/' + this->uri;
    this->fixed_uri += cur_server.locations[this->index].root + '/' + this->uri; 
    this->fixed_uri.erase(this->fixed_uri.length(), 1);

}

void Response::set_autoindex(std::string uri){
    std::vector<std::string> directoryContents;
    DIR* dir = opendir(uri.c_str());
    if (dir == NULL) {
        std::cerr << "Error opening directory." << std::endl;
        return;
    }
    dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        directoryContents.push_back(entry->d_name);
    }
    closedir(dir);
    this->file = "<html><head><title>Auto Index</title></head><body>\n";
    this->file += "<h1>Auto Index</h1>\n";
    this->file += "<ul>";
    for (size_t i = 0; i < directoryContents.size(); ++i) { 
        
        this->file += "<li><a href=\"" + directoryContents[i] + "\">" + directoryContents[i] + "</a></li>\n";
       
    }
    this->file += "</ul>\n";
    this->file += "</body></html>\n";
    this->status_code = "200 OK\r\n";
    std::ostringstream content_length_header;
    content_length_header << this->file.length();
    this->content_length = content_length_header.str();
    this->content_type = "text/html";
}

void Response::file_handler(std::string uri, ServerBlock &cur_server) {
        (void)cur_server;
        if (this->uri == "favicon.ico")
            return;
        std::string path = uri;
        this->file_content = "";

        std::ifstream myfile(path.c_str());

        if (!myfile.is_open()) {
            return; 
        }

        myfile.seekg(0, std::ios::end);
        std::streampos file_size = myfile.tellg();
        myfile.seekg(0, std::ios::beg);

        std::ostringstream oss;
        oss << myfile.rdbuf();
        this->file += oss.str();
        this->status_code = "200 OK\r\n";

        std::ostringstream content_length_header;
        content_length_header << file_size;
        this->content_length = content_length_header.str();

        myfile.close();
    }


void Response::dir_handler(std::string uri, ServerBlock &cur_server){
    (void) cur_server;
    if (uri[uri.length() - 1] != '/'){
        this->status_code = "301 Moved Permanently\r\n";
        }
    else if (uri[uri.length() - 1] == '/'){
        DIR* dir = opendir(uri.c_str());
        dirent* entry;
        bool foundIndexHtml = false;
        while ((entry = readdir(dir)) != NULL) {
            if (std::strcmp(entry->d_name, "index.html") == 0) {
                closedir(dir);
                foundIndexHtml = true;
                break;
            }
        }
        closedir(dir);
        if (foundIndexHtml == true)
            file_handler(uri + "index.html", cur_server);
        else if (foundIndexHtml == false)
            set_autoindex(uri);
    }
    else
        this->status_code = "404 Not Found\r\n\r\n";
}

std::string Response::check_type(std::string path){
    struct stat state;
    if (stat(path.c_str(), &state) != 0)
        return ("File Not Found");
    else if (S_ISDIR(state.st_mode))
        return ("Directory");
    else if (S_ISREG(state.st_mode))
        return ("File");
    else
        return ("Not Found");
}

void Response::loc_match(std::string uri, ServerBlock &cur_server) {    
    this->index = 0;
    std::string best_match;  // Store the best matching location path
    long unsigned int best_match_length = 0;  // Store the length of the best match
    std::string location;
    int length = uri.rfind("/");
    uri.erase(length, uri.length() - length);
    
    while (this->index < cur_server.locations.size()) {
        location = cur_server.locations[this->index].path;
        if (uri == location) {
            this->location = location;
            return;  // Exact match found, no need to continue searching
        }
        // Check if the uri starts with the location and it's a longer match
        if (uri.find(location) == 0 && location.length() > best_match_length) {
            best_match = location;
            best_match_length = location.length();
        }
        this->index++;
    }
    if (!best_match.empty()) {
        this->location = best_match;
        this->index = 0;
    } 
    else {
        this->index = 0;
    }
    if(this->index > 0)
        this->index--;
}

void Response::content_typeFetch(){
    std::string type = this->uri;
    std::string::size_type idx = type.find_last_of('.');
    if (idx != std::string::npos)
        type = type.substr(idx + 1);
    
    if (type == "jpeg" || type == "jpg" || type == "png" || type == "gif" || type == "bmp" || type == "webp" || type == "ico")
        this->content_type = "image/jpeg";
    else if (type == "mp4")
        this->content_type = "video/mp4";
    else if (type == "html" || type == "htm" || type == "php")
        this->content_type = "text/html";
    else if (type == "pdf")
        this->content_type = "application/pdf";
    else
        this->content_type = "text/plain";
}

void Response::response_generator(){
    Error_BODY_GEN();
    if (this->status_code == "204 No Content\r\n"){
        this->response_string = "";
        this->response_string += "HTTP/1.1 204 No Content\r\n";
        this->response_string += "Content-Type: " + this->content_type + "\r\n";
        this->response_string += "Content-length : " + this->content_length + "\r\n\r\n";
        this->response_string += this->file + "\r\n\r\n";
    }
    if (this->status_code == "301 Moved Permanently\r\n")
    {
        this->response_string = "";
        this->response_string = "HTTP/1.1 301 Moved Permanently\r\n";
        this->redirect = "location: " + this->uri + "/\r\n";
        this->response_string += this->redirect + "\r\n\r\n";
    }
    else if (this->status_code == "302 Moved Temporarely\r\n"){
        this->response_string = "";
        this->response_string += "HTTP/1.1 302 Moved Temporarely\r\n";
        this->response_string += this->redirect + "\r\n\r\n";
    }
    else if (this->status_code == "201 Created\r\n"){
        this->response_string = "";
        this->response_string += "HTTP/1.1 201 Created\r\n";
        this->response_string += "Content-Type: " + this->content_type + "\r\n";
        this->response_string += "Content-length: " + this->content_length + "\r\n\r\n";
        this->response_string += this->file + "\r\n\r\n";
        
    }
    
    else if (this->cgi_flag == 1){        
        content_typeFetch();
        this->response_string = "";
        this->response_string += "HTTP/1.1 200 OK\r\n";
        this->response_string += "Content-Type: " + this->content_type + "\r\n";
        this->response_string += "Content-length : " + this->content_length + "\r\n\r\n";
        this->response_string += this->file + "\r\n\r\n";
        }
    else  {
        if (this->content_type == "")
            content_typeFetch();
        this->response_string = "";
        this->response_string += "HTTP/1.1 " + this->status_code;
        this->response_string += "Content-Type: " + this->content_type + "\r\n";
        this->response_string += "Content-length : " + this->content_length + "\r\n\r\n";
        this->response_string += this->file + "\r\n\r\n";
    }
    
}

Response::~Response(){
    
}