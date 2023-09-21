/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Response.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/10 04:45:48 by omi               #+#    #+#             */
/*   Updated: 2023/09/21 05:21:28 by OMI              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/Response.hpp"
#include "../Includes/Parsing.hpp"
#include "../Includes/Multiplexing.hpp"
#include "../Includes/Request.hpp"

Response::Response(){
    // std::cout << "Response constructor called" << std::endl;
}

void Response::init(ServerBlock &cur_server, req &request){
    std::cout << "you're using the init function" <<   std::endl;
    if(method == "GET")
        // std::cout << "GETTING" << std::endl;
        GET(cur_server);
    else if(method == "POST")
        POST(cur_server);
        // std::cout << "POSTING" << std::endl;
    else if(method == "DELETE")
        std::cout << "DELETING" << std::endl;
    (void) request;
}

Response::Response(ServerBlock &cur_server, req &request){
    this->uri = request.uri;
    this->Header = request.Header;
    this->status_code = request.status_code;
    // std::cout << "this : " << this->status_code << std::endl;
    this->http_version = request.http_version;
    this->method = request.method;
    this->body = request.body;
    // std::cout << this->uri << std::endl;
    // uri_fix(this->uri);
    GET(cur_server);   
    // (void) cur_server;
}

void Response::uri_fix(std::string &uri, ServerBlock &cur_server){
    std::cout << "------uri_fix-------" << std::endl; 
    // if (uri[0] == '/')
    //     uri.erase(0, 1);
    // if (uri[uri.length() - 1] == '/')
    //     uri.erase(uri.length() - 1, 1);
    (void)uri;
    // (void)cur_server;
    // std::cout << this->index << " << index\n"; 
    this->fixed_uri = "";
    std::cout << " uri pre : " << this->uri << std::endl;
    this->uri.erase(0, this->location.length());
    std::cout << "prefixed uri : " << this->uri << std::endl;
    std::cout << cur_server.locations[this->index].root << " << HERE " << std::endl;
    this->fixed_uri += cur_server.locations[this->index].root + "/" + this->uri;
    std::cout << "fixed_uri : " << this->fixed_uri << std::endl;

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
    }
    this->file += "</ul>\n";
    this->file += "</body></html>\n";
    this->status_code = "200 OK\r\n";

    // this->body = outputFile.c_str();
    // std::cout << outputFile << std::endl;
}

void Response::file_handler(std::string uri) {
        // First, we need to check if the location has CGI
        std::cout << "requested uri : " << uri << std::endl;
        std::string path = uri;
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
        this->file = oss.str();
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
    // std::cout << "URI  : <<<<<<<<<<<" << uri << std::endl;
    if (uri[uri.length() - 1] != '/'){
        this->status_code = "301 Moved Permanently";  
        uri += '/';
        dir_handler(uri, cur_server);
        // std::cout << "uri : " << uri << std::endl;
        std::cout << "301 Moved Permanently" << std::endl;      
        }
    if (uri[uri.length() - 1] == '/'){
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
        this->status_code = "404 Not Found";
}

std::string Response::check_type(){
    struct stat state;
    // std::cout << "fixed_uri : " << this->fixed_uri.c_str() << std::endl;
    // std::cout << stat(this->uri.c_str(), &state) << std::endl;
    if (stat(this->fixed_uri.c_str(), &state) != 0)
        return ("File Not Found");
    else if (S_ISDIR(state.st_mode))
        return ("Directory");
    else if (S_ISREG(state.st_mode))
        return ("File");
    else
        return ("Unknown");
}

void Response::loc_match(std::string uri, ServerBlock &cur_server) {
    this->index = 0;
    std::string best_match;  // Store the best matching location path
    long unsigned int best_match_length = 0;  // Store the length of the best match
    std::string location;
    std::cout << cur_server.locations.size() << " << SIZE()"<< std::endl;
    while (this->index < cur_server.locations.size()) {
        location = cur_server.locations[this->index].path;
        
        // Check if the uri and location completely match
        if (uri == location) {
            this->location = location;
            // std::cout << this->index << std::endl;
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
    } else {
        // No match found, use a default location
        this->location = "/";
    }
    if(this->index > 0)
        this->index--;
    std::cout << location << " << Location" << "\n";
}

void Response::content_typeFetch(){
    //check the type of the file and return the content type
    //remove everything after the dot
    std::string type = this->fixed_uri;
    std::string::size_type idx = type.rfind('.');
    if (idx != std::string::npos)
        type.erase(0, idx + 1);
    std::cout << "type : " << type << std::endl;
    
    if (type == "jpeg" || type == "jpg" || type == "png" || type == "gif" || type == "bmp" || type == "webp")
        this->content_type = "image/jpeg";
    else if (type == "mp4")
        this->content_type = "video/mp4";
    else if (type == "html" || type == "htm" || type == "txt" || type == "ico")
        this->content_type = "text/html";
    else if (type == "pdf")
        this->content_type = "application/pdf";
    // else
    //     this->content_type = "text/plain";
    
}

void Response::response_generator(){
    std::cout << "response called" << std::endl;
    content_typeFetch();
    // std::cout << this->status_code << std::endl;
    this->response_string = "";
    // this->http_version = "HTTP/1.1";
    this->response_string += "HTTP/1.1";
    this->response_string += " ";
    this->response_string += this->status_code;
    // this->response_string += "Content-Type: video/mp4\r\n";
    this->response_string += "Content-Type: " + this->content_type + "\r\n";
    this->response_string += "Content-length : " + this->content_length + "\r\n\r\n";
    std::cout << this->content_type <<std::endl;
    // std::cout  << "response first line : " << this->response_string << std::endl;
    // std::cout << "status code : " << this->status_code << std::endl;
    // std::ofstream myfile;
    // myfile.open ("example.html");
    // std::map<std::string, std::string>::iterator it;
    // this->response_string += "\n";
    // for (it = this->Header.begin(); it != this->Header.end(); ++it) {
    //     this->response_string += it->first + it->second;
    //     this->response_string += "\n";
    // }
    // std::cout << this->Header["Content-Type"] <<t std::endl;
    this->response_string += this->file + "\r\n\r\n";
    // std::cout << this->file << std::endl;
    // std::cout << this->file << std::endl;
    // myfile << this->file;
    // std::cout << "response : >>>>>>>>>>>>>>> " << this->response_string << std::endl;
    // std::cout << this->response_string << std::endl;
    // std::cout << this->response_string << std::endl;
    // this=>
    // return ("hi");
}
void Response::GET(ServerBlock &cur_server){
    // std::cout << "1st : size : " << cur_server.locations.size() << std::endl;
    // std::cout << cur_server.server_name << std::endl;'
    
    loc_match(this->uri, cur_server);
    // std::cout << "location : " << this->location << std::endl;
    uri_fix(this->location, cur_server);
    // std::cout << "new_location : " << this->fixed_uri << std::endl;
    
    
    // std::cout << "index : " << cur_server.server_name << std::endl;
    // std::cout << this->uri << std::endl;
    // std::cout << check_type() << std::endl;
    if (check_type() == "File"){
        std::cout << "File" << std::endl;
       file_handler(this->fixed_uri);
       }
    else if (check_type() == "Directory")
      dir_handler(this->fixed_uri, cur_server);
    else
        std::cout << "File Not Found" << std::endl;
    response_generator();
    
    // parse_uri();

    //if the uri is not found in root get_requesed_respuce return 404
    //if uri is found get_resource_type return the type of the resource
    //if res is dir check if has '/' at the end if not return 301
    //if res is dir check if has index.html if not and autoindex is off then return 403 else return 200 with autoindex page
    
    //if res is file check if location has CGI 
    
    
}

Response::~Response(){
    // std::cout << "Responsse destructor called" << std::endl;
}

void Response::POST(ServerBlock &cur_server){
    //Check if location supports upload
    
    loc_match(this->uri, cur_server);
    std::cout << "location : " << this->location << std::endl;
}