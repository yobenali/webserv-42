/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Response.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/10 04:45:48 by omi               #+#    #+#             */
/*   Updated: 2023/09/16 00:39:42 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/Response.hpp"
#include "../Includes/Parsing.hpp"
#include "../Includes/Multiplexing.hpp"
#include "../Includes/Request.hpp"



Response::Response(ServerBlock &cur_server, req &request){
    this->uri = request.uri;
    std::cout << "Response constructor called" << std::endl;
    // (void) request;
    GET(cur_server);   
}

std::string Response::file_handler(std::string uri){
    //first we need to check if the location has cgi
    std::string path = uri;
    this->file_content = "";
    std::string line;
    std::ifstream myfile(path.c_str());
    if (!myfile.is_open())
        std::cerr << "Unable to open file" << std::endl;
    std::ostringstream oss;
    oss << myfile.rdbuf();
    line = oss.str();
    // std::cout << line << std::endl;
    // std::cout << file_content << std::endl;
    return (line);
}
std::string Response::dir_handler(std::string uri){
    if (uri[uri.length() - 1] != '/')
        return ("301 Moved Permanently");
    else if (uri[uri.length() - 1] == '/')
        return ("200 OK");
    else
        return ("403 Forbidden");
}

std::string Response::check_type(){
    struct stat state;
    if (stat(this->uri.c_str(), &state) != 0)
        return ("File Not Found");
    else if (S_ISDIR(state.st_mode))
        return ("Directory");
    else if (S_ISREG(state.st_mode))
        return ("File");
    else
        return ("Unknown");
}

void Response::GET(ServerBlock &cur_server){
    std::cout << cur_server.server_name << std::endl;
    // std::cout << this->uri << std::endl;
    check_type();
    if (check_type() == "File")
       std::cout << file_handler(this->uri) << std::endl;
    else if (check_type() == "Directory")
       std::cout << dir_handler(this->uri) << std::endl;
    else
        std::cout << "File Not Found" << std::endl;
    
    // parse_uri();

    //if the uri is not found in root get_requesed_respuce return 404
    //if uri is found get_resource_type return the type of the resource
    //if res is dir check if has '/' at the end if not return 301
    //if res is dir check if has index.html if not and autoindex is off then return 403 else return 200 with autoindex page
    
    //if res is file check if location has CGI 
    
    
}

Response::~Response(){
    std::cout << "Response destructor called" << std::endl;
}