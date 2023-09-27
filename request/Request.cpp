/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/30 01:42:40 by omi               #+#    #+#             */
/*   Updated: 2023/09/26 14:07:37 by OMI              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/Request.hpp"
#include "../Includes/Parsing.hpp"
#include "../Includes/Response.hpp"
#include "../Includes/Multiplexing.hpp"
// #include "../Includes/Response.hpp"

int g_timeout = 0;
req::req(){
    this->flag = 0;
    this->temp_lenght = 0;
    this->Client_Name = "./Temp/Client_" + _NameGEN();
    // std::cout << "request constructor called" << std::endl;
}
std::string req::_NameGEN(){
    std::string name;
    std::string charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < 3; i++)
        name += charset[rand() % charset.length()];
    return (name);
}
// req::req(ServerBlock &cur_server, ClientBlock &client){ 
//     std::cout << "----------" << std::endl;
//     std::string str; 
//     (void) client;
//     str = buffer_append(client);
//     request_line(str, cur_server, client);
//     // std::cout << this->method << std::endl;
//     // std::cout << "size :::: " << cur_server.locations.size() << std::endl;
//     ALLOWED_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;=%";
// }

void req::init(ServerBlock &cur_server, ClientBlock &client){
    //  std::cout << "----------" << std::endl;
    // std::string str; 
    (void) client;
    buffer_append(client, cur_server);
    // this->status_code = "200 OK\r\n";

    // request_line(str, cur_server, client);
    // std::cout << this->method << std::endl;
    // std::cout << "size :::: " << cur_server.locations.size() << std::endl;
    ALLOWED_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;=%";
    
}

void req::buffer_append(ClientBlock &client, ServerBlock &cur_server)
{
	// std::cout << "buffer append" << std::endl;
	//YAha? btw i still havent fixed this issue, ram thing took my time 
	char buf[102400];
	int re;
	
	re = recv(client.socket, buf, 10000, 0);
    // std:: cout << re << std::endl;
		if (re <= 0){
            close (client.socket);
            client.socket = -1;
            return ;
        }
        // buf[re] = '\0';
        
		this->buffers.append(buf,re);
        // file.open("buffer");
        // file.write(buf, re);
		//handle the buffer for the body as a char * 
		//reading and appending should be seperate
		if (this->buffers.find("\r\n\r\n") != std::string::npos && this->flag == 0){
            std::ofstream file(this->Client_Name.c_str(), std::ios::trunc);
            // std::cout << "You're have finished reading the header" << std::endl;
            this->body = this->buffers.substr(this->buffers.find("\r\n\r\n") + 4, this->buffers.length() - this->buffers.find("\r\n\r\n") - 4);
            // std::cout << "the number of bytes you've read from the body : " << this->body.length()  << "------" << std::endl;
            this->temp_lenght += this->body.length();
            file << this->body;
            this->buffers = this->buffers.substr(0, this->buffers.find("\r\n\r\n") + 4);
            // std::cout << "this->buffers :" << this->buffers << std::endl;
            file.close();
            // exit(10);
			request_line(this->buffers, cur_server, client);
            fillMap(this->buffers, cur_server, client);
            contentCheck(cur_server);
            if (Header.count("Content-Length")) {

                long unsigned int test = atoi(Header.find("Content-Length")->second.c_str());
                std::cout << "TEST " << test << std::endl;
                if (this->temp_lenght < test) {
                    std::cout << "You are reading" << std::endl;
                    this->flag = BODY_READ;
                }
            }
            else {
                this->flag = DONE;
                std::cout << "You are done reading" << std::endl;
            }

		}
        else if (this->flag == BODY_READ)
        {    

            std::ofstream file(this->Client_Name.c_str(), std::ios::app);
            
            if (this->temp_lenght < (long unsigned int)atoi(this->Header["Content-Length"].c_str())){
                // int re;
                // char buf[2000];
                //open the file
                // std::ofstream file("buffer", std::ios::app);
                // std::cout << "AT SOME POINT, YOU WERE HERE" << std::endl;
                // re = recv(client.socket, buf, 1024, 0);
                // // std::cout << re << std::endl;
                // if (re <= 0)
                //     return ;
                // this->temp_lenght += re;
                // file.write(buf, re);
                // buf[re] = '\0';
                
                // _leftovers.append(buf,re);      
                // std::cout << "we are here" << std::endl;
                this->body += buf;
                file.write(buf, re);
                this->temp_lenght += re;
                // std::cout << "REQUEST : temp_lenght : " << this->temp_lenght << std::endl;
                
                // this->body += _leftovers;
            }
                file.close();
            if (this->temp_lenght == (unsigned long)atoi(this->Header["Content-Length"].c_str())){
                this->flag = DONE;                
            }
        // std::cout << "REQUEST : temp_lenght : " << this->temp_lenght << std::endl;
        // fillMap(buffer, cur_server, client);
        // return "";

        }
}

void req::request_line(std::string str, ServerBlock &cur_server, ClientBlock &client){
    std::cout << "---------------request_line----------------" << std::endl;
    // std::cout << "body  " << this->body << std::endl;
    std::string line;
    std::istringstream iss(str);
    std::getline(iss, line);
    (void) cur_server;
    (void) client;
    // std::cout << "line : " << line << std::endl;
    this->req_line = line;
    this->method = line.substr(0, line.find(" "));
    this->uri = line.substr(line.find(" ") + 1, line.find(" ", line.find(" ") + 1) - line.find(" ") - 1);
    this->http_version = line.substr(line.find(" ", line.find(" ") + 1) + 1, line.find("\r\n") - line.find(" ", line.find(" ") + 1) - 1);
    // std::cout<< "request >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> " << this->uri << std::endl;
    // fillMap(str, cur_server, client);
}

void req::fillMap(std::string str, ServerBlock &cur_server, ClientBlock &client){
    (void) cur_server;
    (void) client;
    g_timeout++;
    // std::cout << "g_timeout : " << g_timeout << std::endl;
    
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
    std::map<std::string, std::string>::iterator it;
    // for (it = this->Header.begin(); it != this->Header.end(); ++it) {
    //     if (it->first == "Content-Length")
    //         std::cout << "Key: " << it->first << " | Value: " << it->second << std::endl;
        
    // }
    // exit(10);

    //1st : create the file to store the body 
    //2nd : recv to the file exactly the content length
    //3rd : 
  
    // std::ifstream file;
    // std::cout << this->method << std::endl;
    // std::cout << this->uri << std::endl;
   std::cout << "-------------request completed-----------" << std::endl;
        // if (this->body.size() > (long unsigned int)atoi(this->Header["Content-Length"].c_str()))
        //     this->body = this->body.substr(0, atoi(this->Header["Content-Length"].c_str()));
    // std::cout << "SIZE AFTER : " << this->body.size() << std::endl;

}

//400 if the transfer-encoding doesn't exit || content length doesn't exist 
//400 if the content length null and the mothod is post
//400 if request uri contains a bad character

// void req::status_error(std::string str){
//     this->status_code = str;
//     std::cout << "status code: " << this->status_code << std::endl;
// }

void req::contentCheck(ServerBlock &cur_server){
    std::cout << "---------------content_check----------------" << std::endl;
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
        else if(this->method != "GET" && this->method != "POST" && this->method != "DELETE")
            this->status_code = "501 Not Implemented\r\n";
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
//    this->flag = DONE;
//    std::cout << this->flag << std::endl;
   std::cout << "-------------centent check completed-----------" << std::endl;

}




req::~req(){
    // delete this;
    // std::cout << "request destructor called" << std::endl;
}