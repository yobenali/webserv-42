/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omi <omi@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/30 01:42:40 by omi               #+#    #+#             */
/*   Updated: 2023/09/11 23:47:48 by omi              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/Request.hpp"
#include "../Includes/Parsing.hpp"
// #include "../Includes/Response.hpp"

req::req(std::string str){   
    request_line(str);
    ALLOWED_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;=%";
}

void req::request_line(std::string str){
    std::string line;
    std::istringstream iss(str);
    std::getline(iss, line);
    this->method = line.substr(0, line.find(" "));
    this->uri = line.substr(line.find(" ") + 1, line.find(" ", line.find(" ") + 1) - line.find(" ") - 1);
    this->http_version = line.substr(line.find(" ", line.find(" ") + 1) + 1, line.find("\r\n") - line.find(" ", line.find(" ") + 1) - 1);
    std::cout<< "uri : " << this->uri << std::endl;
    fillMap(str);
}

void req::fillMap(std::string str){
    std::string line;
    std::istringstream iss(str);
    std::getline(iss, line);
    while (std::getline(iss, line)){
        int colon_pos = line.find(": ");
        std::string key = line.substr(0, colon_pos);
        std::string value = line.substr(colon_pos + 2, line.find("\r\n") - colon_pos - 2);
        this->Header.insert(std::pair<std::string, std::string>(key, value));
        }
    std::map<std::string, std::string>::iterator it;
    for (it = this->Header.begin(); it != this->Header.end(); ++it) {
        std::cout << "Key: " << it->first << " | Value: " << it->second << std::endl;
    }
    contentCheck();

}

//400 if the transfer-encoding doesn't exit || content length doesn't exist 
//400 if the content length null and the mothod is post
//400 if request uri contains a bad character

void req::status_error(std::string str){
    this->status_code = str;
    std::cout << "status code: " << this->status_code << std::endl;
}

void req::contentCheck(){
    std::map<std::string, std::string>::iterator it;
    std::cout << "uri length : " <<this->uri.length() << std::endl;
    for (unsigned long int i = 0; i < this->uri.length(); i++){
        if (this->ALLOWED_CHARS.find(this->uri[i]) != std::string::npos){
            status_error("400 Bad Request : URI contains bad character");
            break;
        }
    }
    for (it = this->Header.begin(); it != this->Header.end(); ++it){
        if (it->first == "Transfer-Encoding" && it->second != "chunked\r")
            status_error("400 Bad Request");
        else if (it->first == "Content-Length" && it->second == "0\r" && this->method == "POST")
            status_error("400 Bad Request");
        else if (it->first == "Content-Length" && it->second.length() > 2048)
            status_error("414 URI Too Long");
        else if(it->second != "chunked\r" || (this->method != "GET" && this->method != "POST" && this->method != "DELETE")){
            status_error("501 Not Implemented");
              break;
        }
    }
    //check if the location match the uri ()
    if(method == "GET")
        GET();
    else if(method == "POST")
        std::cout << "POSTING" << std::endl;
    else if(method == "DELETE")
        std::cout << "DELETING" << std::endl;
}

void req::parse_uri(){
    // ServerBlock Server_Block;
    // std::vector<ServerBlock>::iterator it = ServerBlock->locations.begin(); 
    // // ServerBlock Server_Block;
    // std::cout << it->first << std::endl;
    //check if the uri exist in the location vector
}
void req::GET(){
    parse_uri();
    //if the uri is not found in root get_requesed_respuce return 404
    //if uri is found get_resource_type return the type of the resource
    //if res is dir check if has '/' at the end if not return 301
    //if res is dir check if has index.html if not and autoindex is off then return 403 else return 200 with autoindex page
    
    //if res is file check if location has CGI 
    
    
}

req::~req(){
    // std::cout << "request destructor called" << std::endl;
}