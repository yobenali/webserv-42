/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   POST.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/21 22:20:15 by OMI               #+#    #+#             */
/*   Updated: 2023/09/26 13:33:22 by OMI              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/Response.hpp"

void Response::selectUP_location(ServerBlock &cur_server){
    if (cur_server.locations[this->index].upload_path.empty())
        this->status_code = "404 Not Found";
    else
        this->UP_path = cur_server.locations[this->index].upload_path;
    // stat(this->UP_path.c_str(), );
}

std::string Response::NameGEN(){
    std::string name;
    std::string charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < 3; i++)
        name += charset[rand() % charset.length()];
    return (name);
}

void Response::File_append(){
    std::string name = NameGEN();
    this->UP_path.append(this->uri);
    this->UP_path += name;
    this->UP_path += this->content_type;
    // std::cout << "content type" << this->content_type << std::endl;
    std::ifstream file(this->Client_Name.c_str());

    file.seekg(0, std::ios::end);
    std::streampos fileSize = file.tellg();
    file.seekg(0, std::ios::beg);

    // Convert fileSize to a string
    std::ostringstream fileSizeStream;
    fileSizeStream << fileSize;

    
    std::ofstream _ofile(this->UP_path.c_str());
    // std::cout << "path : " << this->UP_path  << std::endl;
    // std::cout << "bodyPOST SIZE : " << this->body.size() << std::endl;
    _ofile << file.rdbuf();
    _ofile.close();
    unlink(this->Client_Name.c_str());
    this->content_length =  fileSizeStream.str();
}

void Response::reverse_MIME_lookup(){
    std::map<std::string, std::string>::iterator it;
    for (it = this->_Header.begin(); it != this->_Header.end(); ++it) {
       if (it->first == "Content-Type")
            this->MIME_type = it->second;
    }
    // std::cout << "content typeee : " << this->MIME_type << std::endl;
//IMAGES
    if (this->MIME_type == "image/jpeg\r")
        this->content_type = ".jpeg";
    else if (this->MIME_type == "image/webp\r")
        this->content_type = ".webp";
    else if (this->MIME_type == "image/gif\r")
        this->content_type = ".gif";
    else if (this->MIME_type == "image/png\r")
        this->content_type = ".png";
    else if (this->MIME_type == "image/svg+xml\r")
        this->content_type = ".svg";
//VIDEOS
    else if (this->MIME_type == "video/mp4\r"){
        this->content_type = ".mp4";
    }
    else if (this->MIME_type ==  "video/webm\r")
        this->content_type = ".webm";
    else if (this->MIME_type == "video/ogg\r")
        this->content_type = ".ogg";
    else if (this->MIME_type == "video/mpeg\r")
        this->content_type = ".mpeg";
    else if (this->MIME_type == "video/quicktime\r")
        this->content_type = ".mov";
//AUDIO
    else if (this->MIME_type == "audio/mpeg\r")
        this->content_type = ".mp3";
    else if (this->MIME_type == "audio/x-m4a\r")
        this->content_type = ".m4a";
//TEXT / OTHER
    else if (this->MIME_type == "application/x-httpd-php\r")
        this->content_type = ".php";
    else if (this->MIME_type == "text/html\r")
        this->content_type = ".html";
    else if (this->MIME_type == "application/pdf\r")
        this->content_type = ".pdf";
    else if (this->MIME_type ==  "application/zip\r")
        this->content_type = ".zip";
    else if (this->MIME_type == "text/plain")
        this->content_type = ".txt";
    
    // else if ()
}

void Response::POST(ServerBlock &cur_server, req &request){
    std::cout  << "-----POST-------" << std::endl;
    loc_match(this->uri, cur_server);    
    if (size_check(cur_server, request)){
        this->status_code = "413 Request Entity Too Large\r\n";
        response_generator();
        return;
    }
    else if (!check_Method(cur_server, request)){
        this->status_code = "405 Method Not Allowed\r\n";
        response_generator();
    }
    
    else if (this->uri.find(".php") != std::string::npos){
        initEnv(cur_server, request);
    }
    else {
        std::cout << "YOU HAVE A FILE TO WORK WITH" << std::endl;
        reverse_MIME_lookup();
        std::cout << "YOUR FILE TYPE : " << this->content_type << std::endl;
        selectUP_location(cur_server);
        std::cout << "YOUR UP_path : " << this->UP_path << std::endl;
        File_append();
        std::cout << "YOUR APPENDED FILE LENGTH : " << this->content_length << std::endl;
        this->status_code = "201 Created\r\n";
        response_generator();
    }
    std::cout << "YOUR URI : " << this->uri << std::endl;
    // (void) request;
}