/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Response.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youssef <youssef@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/10 04:45:48 by omi               #+#    #+#             */
/*   Updated: 2023/09/24 06:29:59 by youssef          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/Response.hpp"
#include "../Includes/Parsing.hpp"
#include "../Includes/Multiplexing.hpp"
#include "../Includes/Request.hpp"
#include <string>

Response::Response(){
    // std::cout << "Response constructor called" << std::endl;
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
    // char **env;
    pid_t pid;
    std::string cgi_path;
    int fd_in, fd_out;
    FILE* inFile = tmpfile();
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
    if (write(fd_in, request.body.c_str(), request.body.size()) == -1)
    {
        this->status_code = "500 Internal Server Error\r\n";
        return ;
    }
    pid = fork();
    lseek(fd_in, 0, SEEK_SET);
    if (pid == -1)
    {
        std::cerr << "Fork() Failed Error : " << errno << std::endl;
        this->status_code = "500 Internal Server Error\r\n";
        return ;
    }
    else if (pid == 0)
    {
        if (dup2(fd_out, STDOUT_FILENO) == -1)
        {
            std::cerr << "dup2() Failed Error : " << errno << std::endl;
            write(fd_out, "500\r\n", 6);
        }
        if (dup2(fd_in, STDIN_FILENO) == -1)
        {
            std::cerr << "dup2() Failed Error : " << errno << std::endl;
            write(fd_out, "500\r\n", 6);
        }
        if (strrchr(request.uri.c_str(), '.') == NULL)
            cgi_path = "";
        if (!strcmp(strrchr(cur_server.locations[this->index].cgi_path.c_str(), '/') + 1, "php-cgi"))
            cgi_path = this->cgi_uri + request.uri;
        
        // else if (!strcmp(strrchr(cur_server.locations[this->index].cgi_path.c_str(), '/') + 1, "python3") && !strcmp(strrchr(request.uri.c_str(), '.') + 1, "py"))
            // cgi_path = cur_server.locations[this->index].cgi_path;
        char * const argv[3] = {
            (char *) cur_server.locations[this->index].cgi_path.c_str(),
            (char *) cgi_path.c_str(),
            NULL
        };
        // std::cerr << "cgi_path: " << cgi_path << '\n';
        // std::cerr << "argv : " <<  argv[0] << std::endl;
        // std::cerr << "argv : " <<  argv[1] << std::endl;
        // std::cerr << "argv : " <<  argv[2] << std::endl;
        
        if (execve(cur_server.locations[this->index].cgi_path.c_str(), argv, (char * const *)env) == -1)
        {
            std::cerr << "execve() Failed Error : " << errno << std::endl;
            perror("Error :");
            write(fd_out, "500\r\n", 6);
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
            // std::cout << buff << std::endl;
            this->file.append(buff);           //here i need to append the buffer 
        }
        std::cout << "start THE FILE \n"  << this->file <<  "\n <<<<<<<<<THATS THE BODY>>>>>>>>>>>" <<  std::endl;
    }
    close(fd_in);
    close(fd_out);
    fclose(inFile);
    fclose(outFile);
    // for (long unsigned int i = 0; i < vecEnv.size(); i++)
    //     free ( env[i]);
    delete [] env;
    // if (pid == 0)
    //    exit(10);
    std::stringstream tmp(this->file);
    std::string line;
    if (std::getline(tmp, line))
    {
        if (line.find("Content-type:") != std::string::npos)
        {
            std::string str = "Content-type:";
            std::string word;
            std::stringstream contentStram(line);
            contentStram >> str >> word;
            std::cout << word << "THATS THE WORD\n";
            this->content_type = word + " charset=UTF-8";
        }
    }
    this->content_length = this->file;
    std::cout << "content_length-------------" << this->content_length << std::endl;
    response_generator();
    //here i need to generate a response
}


void Response::initEnv(ServerBlock &cur_server, req &request)
{   
    std::vector<std::string> vecEnv;
    if (request.Header.find("Accept") != request.Header.end())
        vecEnv.push_back(std::string("HTTP_ACCEPT=") + request.Header["Accept"]);
    // if (request.method == "POST"){
        
    // }

    vecEnv.push_back(std::string("SCRIPT_NAME=") + cur_server.locations[this->index].cgi_path);
    vecEnv.push_back(std::string("PATH_TRANSLATED=") + this->cgi_uri + request.uri);
    if (request.method == "POST")
    if (request.Header.find("Content-Type") != request.Header.end())
        vecEnv.push_back(std::string("CONTENT-TYPE=") + request.Header["Content-Type"]);
    if (request.Header.find("Content-lenght") != request.Header.end())
        vecEnv.push_back(std::string("CONTENT_LENGTH=") + request.Header["Content-Length"]);   
    vecEnv.push_back(std::string("PATH_INFO=") + this->cgi_uri + request.uri);
    vecEnv.push_back(std::string("REDIRECT_STATUS=200"));
    vecEnv.push_back(std::string("REQUEST_METHOD=") + request.method);
    vecEnv.push_back(std::string("QUERY_STRING=") + request.query);
    vecEnv.push_back(std::string("SERVER_PORT=") + cur_server.port);
    if (request.Header.find("Host") != request.Header.end())
        vecEnv.push_back(std::string("SERVER_NAME=") + request.Header["Host"]);
    execCgi(cur_server, request, vecEnv);
   
    // for (long unsigned int i = 0; i < vecEnv.size(); i++)
    //     std::cout << "env >>>>> :" << vecEnv[i] << std::endl;
}
void Response::init(ServerBlock &cur_server, req&request){
    // std::cout << "you're using the init function" <<   std::endl;
    if(method == "GET"){
        GET(cur_server, request);}
        // std::cout << "GETTING" << std::endl;
    else if(method == "POST")
        POST(cur_server);
        // std::cout << "POSTING" << std::endl;
    else if(method == "DELETE")
        std::cout << "DELETING" << std::endl;
    
    (void) request;
    
}

Response::Response(ServerBlock &cur_server, req &request){
    this->req_line = request.req_line;
    this->uri = request.uri;
    this->Header = request.Header;
    this->status_code = request.status_code;
    // std::cout << "this : " << this->status_code << std::endl;
    this->http_version = request.http_version;
    this->method = request.method;
    this->body = request.body;
    init(cur_server, request);
    // std::cout << this->uri << std::endl;
    // uri_fix(this->uri);
    // GET(cur_server);   
    // (void) cur_server;
}

void Response::uri_fix(std::string &uri, ServerBlock &cur_server){
    std::cout << "------uri_fix-------" << std::endl; 
    // if (uri[0] == '/')
    //     uri->erase(0, 1);
    // if (uri[uri.length() - 1] == '/')
    //     uri.erase(uri.length() - 1, 1);
    (void)uri;
    // std::cout << this->index << " << index\n";
    // (void)cur_server;
    // std::cout << this->index << " << index\n"; 
    this->fixed_uri = "";
    // std::cout << " uri pre : " << this->uri << std::endl;
    this->uri.erase(0, this->location.length());
    // std::cout << "prefixed uri : " << this->uri << std::endl;
    // std::cout << "location : " << cur_server.locations[this->index].root << std::endl;
    // std::cout << cur_server.locations[this->index].root << " << HERE " << std::endl;
    this->cgi_uri = cur_server.locations[this->index].root;
    this->fixed_uri += cur_server.locations[this->index].root + '/' + this->uri; 
    // std::cout << "fixed_uri --------: " << cur_server.locations[this-].path << std::endl;

}

void Response::set_autoindex(std::string uri){
    std::cout << "set_autoindex" << std::endl;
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
       
        // std::cout << directoryContents[i] << std::endl;
    }

    this->file += "</ul>\n";
    this->file += "</body></html>\n";
    this->status_code = "200 OK\r\n";
    std::cout << "size  :  " << this->file.length() << std::endl;
    std::ostringstream content_length_header;
    content_length_header << this->file.length();
    this->content_length = content_length_header.str();
    // this->content_length = std::wstring(this->file.length());
    // std::cout << "thiiiii"  << this->content_length << std::endl;


    // this->body = outputFile.c_str();
    // std::cout << outputFile << std::endl;
}

void Response::file_handler(std::string uri, ServerBlock &cur_server) {
        // std::cout << ">>>>>>>>>>>>file_handler" << std::endl;
        (void)cur_server;
        // if (!cur_server.locations[this->index].cgi_path.empty())// First, we need to check if the location has CGI
        if (this->uri == "favicon.ico")
            return;
        // std::cout << "requested uri : " << uri << std::endl;
        std::string path = uri;
        // std::cout << "uri : >>>>>" << uri << std::endl;
        this->file_content = "";

        std::ifstream myfile(path.c_str());

        if (!myfile.is_open()) {
            std::cerr << "Unable to open file" << std::endl;
            return; // Exit the function if the file cannot be opened
        }

        // Calculate the content length of the file
        myfile.seekg(0, std::ios::end);
        std::streampos file_size = myfile.tellg();
        myfile.seekg(0, std::ios::beg);

        // Read the file into a string
        std::ostringstream oss;
        oss << myfile.rdbuf();
        this->file += oss.str();
        this->status_code = "200 OK\r\n";

        // Set the content length in the response
        std::ostringstream content_length_header;
        // content_length_header << "Content-Length: " << file_size << "\r\n";
        content_length_header << file_size;
        this->content_length = content_length_header.str();

        myfile.close();
    }


void Response::dir_handler(std::string uri, ServerBlock &cur_server){
    (void) cur_server;
    std::cout << "-----dir----" << std::endl;
    if (uri[uri.length() - 1] != '/'){
        // std::cout << "----------301 Moved Permanently----------" << std::endl;
        this->status_code = "301 Moved Permanently\r\n";
        // this->uri += "/";
        // GET(cur_server);
        // loc_match(uri, cur_server);
        // dir_handler(cur_server.locations[this->index].root, cur_server);
        // std::cout << "uri : " << uri << std::endl;     
        }
    else if (uri[uri.length() - 1] == '/'){
        DIR* dir = opendir(uri.c_str());
        dirent* entry;
        bool foundIndexHtml = false;
        while ((entry = readdir(dir)) != NULL) {
            if (std::strcmp(entry->d_name, "index.html") == 0) {
                closedir(dir);
                foundIndexHtml = true;
                break;// Found index.html in the directory
            }
        }
        // closedir(dir);
        if (foundIndexHtml == true)
            std::cout << "yay" << std::endl;
        else if (foundIndexHtml == false)
            set_autoindex(uri);
    }
        //check if dir has index.html
        // this->status_code = "200 OK"; // Check if index.html exists
    else
        this->status_code = "404 Not Found\r\n\r\n";
}

std::string Response::check_type(std::string path){
    struct stat state;
    // std::cout << "fixed_uri : " << this->fixed_uri.c_str() << std::endl;
    // std::cout << stat(this->uri.c_str(), &state) << std::endl;
    if (stat(path.c_str(), &state) != 0)
        return ("File Not Found");
    else if (S_ISDIR(state.st_mode))
        return ("Directory");
    else if (S_ISREG(state.st_mode))
        return ("File");
    else
        return ("Unknown");
}

void Response::loc_match(std::string uri, ServerBlock &cur_server) {
    std::cout << "----------loc_match called------------" << std::endl;
    
    this->index = 0;
    std::string best_match;  // Store the best matching location path
    long unsigned int best_match_length = 0;  // Store the length of the best match
    std::string location;
    int length = uri.rfind("/");
    uri.erase(length, uri.length() - length);
    std::cout << "REQUESTED URI : " << uri << std::endl;
    // std::cout << uri << " <<<<<<<<<< NEWuri " << std::endl;
    // std::cout << this->uri << " <<<<<<<<<<<<<< uri\n";
    // std::cout << cur_server.locations.size() << " << SIZE()"<< std::endl;
    while (this->index < cur_server.locations.size()) {
        location = cur_server.locations[this->index].path;
        // std::cout << "location : " << location << std::endl;
        
            // std::cout << uri << " <<<<<<<<<< uri " << std::endl;
        // Check if the uri and location completely match
        if (uri == location) {
            this->location = location;
            // std::cout << this->location << " <<<<<<<<<< location" << std::endl;
            // std::cout << this->index << std::endl;
            // std::cout << this->location << " <<<<<<<<<< location" << std::endl;
            return;  // Exact match found, no need to continue searching
        }
        // Check if the uri starts with the location and it's a longer match
        if (uri.find(location) == 0 && location.length() > best_match_length) {
            best_match = location;
            best_match_length = location.length();
        }
        this->index++;
    }
    // If we reached here, no exact match was found, use the best prefix match
    if (!best_match.empty()) {
        this->location = best_match;
        // std::cout << this->location << " <<<<<<<<<< location" << std::endl;
        this->index = 0;
    } 
    else {
        // No match found, use a default location
        // this->index = 0;
        this->index = 0;
    }
    if(this->index > 0)
        this->index--;
    
    // std::cout << "this ------------>" << this->index << std::endl;
    // std::cout << cur_server.locations[this->index].root << " << ROOT Location" << "\n";
}

void Response::content_typeFetch(){
    //check the type of the file and return the content type
    //remove everything after the dot
    std::string type = this->fixed_uri;
    std::string::size_type idx = type.rfind('.');
    if (idx != std::string::npos)
        type.erase(0, idx + 1);
    // std::cout << "type : " << type << std::endl;
    
    if (type == "jpeg" || type == "jpg" || type == "png" || type == "gif" || type == "bmp" || type == "webp")
        this->content_type = "image/jpeg";
    else if (type == "mp4")
        this->content_type = "video/mp4";
    else if (type == "html" || type == "htm" || type == "txt")
        this->content_type = "text/html";
    else if (type == "pdf")
        this->content_type = "application/pdf";
    // else if (type == "php")
        // this->content_type = "application/x-httpd-php";
    else
        this->content_type = "text/html";
    
}

void Response::response_generator(){
    std::cout << "response called" << std::endl;
    content_typeFetch();
    // this->status_code = "200 OK\r\n";
    if (this->status_code == "301 Moved Permanently\r\n")
    {
        this->response_string = "";
        // std::cout << "----------" << this->uri << std::endl;
        this->response_string = "HTTP/1.1 301 Moved Permanently\r\n";
        this->redirect = "location: " + this->uri + "/\r\n";
        // std::cout << this->redirect << "<<<<<<<<<" << std::endl;
        this->response_string += this->redirect + "\r\n\r\n";
    }
    // std::cout << this->status_code << std::endl;
    else  {
        this->response_string = "";
        // this->http_version = "HTTP/1.1";
        this->response_string += "HTTP/1.1";
        this->response_string += " ";
        this->response_string += this->status_code;
        // this->response_string += "Content-Type: video/mp4\r\n";
        this->response_string += "Content-Type: " + this->content_type + "\r\n";
        this->response_string += "Content-length : " + this->content_length + "\r\n\r\n";
        // std::cout << this->content_type <<std::endl;
        this->response_string += this->file + "\r\n\r\n";
        std::cout << this->response_string << "\n<<<<<<<<<<<<THATS THE STRING>>>>>>>>>>>\n"; 
    }
}

Response::~Response(){
    // delete this;
    // std::cout << "Responsse destructor called" << std::endl;
}