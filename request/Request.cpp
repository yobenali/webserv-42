/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/30 01:42:40 by omi               #+#    #+#             */
/*   Updated: 2023/10/04 19:49:02 by OMI              ###   ########.fr       */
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
}
std::string req::_NameGEN(){
    std::string name;
    std::string charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < 3; i++)
        name += charset[rand() % charset.length()];
    return (name);
}

void req::init(ServerBlock &cur_server, ClientBlock &client){
    buffer_append(client, cur_server);
    ALLOWED_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;=%";
    
}

void req::buffer_append(ClientBlock &client, ServerBlock &cur_server)
{
	char buf[102400];
	int re;
	
	re = recv(client.socket, buf, 10000, 0);
		if (re <= 0){
            close (client.socket);
            client.socket = -1;
            return ;
        }
		this->buffers.append(buf,re);

		if (this->buffers.find("\r\n\r\n") != std::string::npos && this->flag == 0){
            std::ofstream file(this->Client_Name.c_str(), std::ios::trunc);
            this->body = this->buffers.substr(this->buffers.find("\r\n\r\n") + 4, this->buffers.length() - this->buffers.find("\r\n\r\n") - 4);
            this->temp_lenght += this->body.length();
            file << this->body;
            this->buffers = this->buffers.substr(0, this->buffers.find("\r\n\r\n") + 4);
            file.close();
			request_line(this->buffers);
            fillMap(this->buffers);
            contentCheck(cur_server);
            if (Header.count("Content-Length")) {

                long unsigned int test = atoi(Header.find("Content-Length")->second.c_str());
                if (this->temp_lenght < test) {
                    this->flag = BODY_READ;
                }
            }
            else {
                this->flag = DONE;
            }

		}
        else if (this->flag == BODY_READ)
        {    

            std::ofstream file(this->Client_Name.c_str(), std::ios::app);
            
            if (this->temp_lenght < (long unsigned int)atoi(this->Header["Content-Length"].c_str())){
                this->body += buf;
                file.write(buf, re);
                this->temp_lenght += re;
            }
                file.close();
            if (this->temp_lenght == (unsigned long)atoi(this->Header["Content-Length"].c_str())){
                this->flag = DONE;                
            }
        }
}

void req::request_line(std::string str){
    std::string line;
    std::istringstream iss(str);
    std::getline(iss, line);
    this->req_line = line;
    this->method = line.substr(0, line.find(" "));
    this->uri = line.substr(line.find(" ") + 1, line.find(" ", line.find(" ") + 1) - line.find(" ") - 1);
    this->http_version = line.substr(line.find(" ", line.find(" ") + 1) + 1, line.find("\r\n") - line.find(" ", line.find(" ") + 1) - 1);
}

void req::fillMap(std::string str){
    g_timeout++;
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
    std::map<std::string, std::string>::iterator it;

}

void req::contentCheck(ServerBlock &cur_server){
    (void)cur_server;
    std::map<std::string, std::string>::iterator it;
    for (unsigned long int i = 0; i < this->uri.length(); i++){
        if (this->ALLOWED_CHARS.find(this->uri[i]) != std::string::npos){
            this->status_code ="400 Bad Request : URI contains bad character\r\n";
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
    
}




req::~req(){

}