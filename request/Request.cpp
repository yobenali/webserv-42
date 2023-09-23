/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/30 01:42:40 by omi               #+#    #+#             */
/*   Updated: 2023/09/23 04:48:56 by OMI              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/Request.hpp"
#include "../Includes/Parsing.hpp"
#include "../Includes/Response.hpp"
#include "../Includes/Multiplexing.hpp"
// #include "../Includes/Response.hpp"

req::req(){
    // std::cout << "request constructor called" << std::endl;
}
req::req(ServerBlock &cur_server, ClientBlock &client){ 
    std::cout << "----------" << std::endl;
    std::string str; 
    (void) client;
    str = buffer_append(client);
    request_line(str, cur_server, client);
    // std::cout << this->method << std::endl;
    // std::cout << "size :::: " << cur_server.locations.size() << std::endl;
    ALLOWED_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;=%";
}


std::string req::buffer_append(ClientBlock &client)
{
	std::cout << "buffer append" << std::endl;
	//YAha? btw i still havent fixed this issue, ram thing took my time 
	std::string buffer;
	char buf[102400];
	int re;
	
	re = recv(client.socket, buf, 10000, 0);
    std:: cout << re << std::endl;
		if (re <= 0)
			return "";
        buf[re] = '\0';
        
		buffer.append(buf,re);
		//handle the buffer for the body as a char * 
		//reading and appending should be seperate
		if (buffer.find("\r\n\r\n") != std::string::npos){
			return (buffer);
		}
        else 
           this->body += buffer.substr(buffer.find("\r\n\r\n") + 4, buffer.length() - buffer.find("\r\n\r\n") - 4);
        std::cout << "body : " << this->body << std::endl;
        return (buffer);
		// std::cout << "buffer : \n " << buffer << std::endl;
	// return (buffer);
//IT DOES (approx 200MB/sec) kinda yeah, btw u dropping lot of vocal frames
}

void req::request_line(std::string str, ServerBlock &cur_server, ClientBlock &client){
    // std::cout << "---------------request_line----------------" << std::endl;
    std::string line;
    std::istringstream iss(str);
    std::getline(iss, line);
    // std::cout << "line : " << line << std::endl;
    this->req_line = line;
    this->method = line.substr(0, line.find(" "));
    this->uri = line.substr(line.find(" ") + 1, line.find(" ", line.find(" ") + 1) - line.find(" ") - 1);
    this->http_version = line.substr(line.find(" ", line.find(" ") + 1) + 1, line.find("\r\n") - line.find(" ", line.find(" ") + 1) - 1);
    std::cout<< "request >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> " << this->uri << std::endl;
    fillMap(str, cur_server, client);
}

void req::fillMap(std::string str,ServerBlock &cur_server, ClientBlock &client){
    // std::cout << "---------------fill_map----------------" << std::endl;
    std::string line;
    std::istringstream iss(str);
    std::getline(iss, line);
    while (std::getline(iss, line) && line != "\r"){
        int colon_pos = line.find(": ");
        std::string key = line.substr(0, colon_pos);
        std::string value = line.substr(colon_pos + 2, line.find("\r\n") - colon_pos - 2);
        this->Header.insert(std::pair<std::string, std::string>(key, value));
    }
    while (std::getline(iss, line) && line != "\r"){
        this->body += line + "\n" ;
        }
    // std::cout << "body : " << this->body;
    // std::cout << this->body << std::endl;
    // std::map<std::string, std::string>::iterator it;
    // for (it = this->Header.begin(); it != this->Header.end(); ++it) {
    //     std::cout << "Key: " << it->first << " | Value: " << it->second << std::endl;
    // }
    // exit(10);
    std::cout << "SIZE BEFORE : " << this->body.size() << std::endl;
    while (this->body.size() < (long unsigned int)atoi(this->Header["Content-Length"].c_str())){
        std::string buffer;
        char buf[102400];
        int re;
        std::cout << "AT SOME POINT, YOU WERE HERE" << std::endl;
        re = recv(client.socket, buf, 10000, 0);
        buf[re] = '\0';
        buffer.append(buf,re);
        this->body += buffer;
    }
    std::cout << "SIZE AFTER : " << this->body.size() << std::endl;
    contentCheck(cur_server);

}

//400 if the transfer-encoding doesn't exit || content length doesn't exist 
//400 if the content length null and the mothod is post
//400 if request uri contains a bad character

// void req::status_error(std::string str){
//     this->status_code = str;
//     std::cout << "status code: " << this->status_code << std::endl;
// }

void req::contentCheck(ServerBlock &cur_server){
    // std::cout << "---------------content_check----------------" << std::endl;
    (void)cur_server;
    std::map<std::string, std::string>::iterator it;
    // std::cout << "uri length : " <<this->uri.length() << std::endl;
    for (unsigned long int i = 0; i < this->uri.length(); i++){
        if (this->ALLOWED_CHARS.find(this->uri[i]) != std::string::npos){
            this->status_code ="400 Bad Request : URI contains bad character";
            break;
        }
    }
    for (it = this->Header.begin(); it != this->Header.end(); ++it){
        if (it->first == "Transfer-Encoding" && it->second != "chunked\r")
            this->status_code = "400 Bad Request\r\n";
        else if (it->first == "Content-Length" && it->second == "0\r" && this->method == "POST")
            this->status_code = "400 Bad Request\r\n";
        else if (it->first == "Content-Length" && it->second.length() > 2048)
            this->status_code = "414 URI Too Long\r\n";
        else if(it->second != "chunked\r" || (this->method != "GET" && this->method != "POST" && this->method != "DELETE")){
            // status_error("501 Not Implemented");
              break;
        }
    }
    
    // std::cout << "THIS : " << this->uri << std::endl;

    //check if the location match the uri ()
    // if(method == "GET")
    //     // std::cout << "GETTING" << std::endl;

    //     Response res(cur_server, *this);
    // else if(method == "POST")
    //     std::cout << "POSTING" << std::endl;
    // else if(method == "DELETE")
    //     std::cout << "DELETING" << std::endl;
}




req::~req(){
    // delete this;
    // std::cout << "request destructor called" << std::endl;
}