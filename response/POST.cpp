/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   POST.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/21 22:20:15 by OMI               #+#    #+#             */
/*   Updated: 2023/09/24 23:07:06 by OMI              ###   ########.fr       */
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

void Response::File_append(){
    this->UP_path.append(this->uri);
    this->UP_path += "file";
    this->UP_path += this->content_type;
    std::ifstream file("1st part");

    file.seekg(0, std::ios::end);
    std::streampos fileSize = file.tellg();
    file.seekg(0, std::ios::beg);

    // Convert fileSize to a string
    std::ostringstream fileSizeStream;
    fileSizeStream << fileSize;

    
    std::ofstream _ofile(this->UP_path.c_str());
    std::cout << "path : " << this->UP_path  << std::endl;
    // std::cout << "bodyPOST SIZE : " << this->body.size() << std::endl;
    _ofile << file.rdbuf();
    _ofile.close();
    this->content_length =  fileSizeStream.str();
}

void Response::reverse_MIME_lookup(){
    std::map<std::string, std::string>::iterator it;
    for (it = this->_Header.begin(); it != this->_Header.end(); ++it) {
       if (it->first == "Content-Type")
            this->MIME_type = it->second;
    }
    std::cout << "content typeee : " << this->MIME_type << std::endl;
    if (this->MIME_type == "image/jpeg\r")
        this->content_type = ".jpeg";
    else if (this->MIME_type == "video/mp4\r")
        this->content_type == ".mp4";
    else if (this->MIME_type == "application/x-httpd-php\r")
        this->content_type = ".php";
    else if (this->MIME_type == "text/html\r")
        this->content_type = ".html";
}

void Response::POST(ServerBlock &cur_server){
    std::cout << "POST" << std::endl;
    loc_match(this->uri, cur_server);
    std::cout << "----------------------------iterator---------------------------------" << std::endl;
    
    
    // uri_fix(this->uri, cur_server);
    
    reverse_MIME_lookup();
    selectUP_location(cur_server);
    File_append();
    std::cout << "--------------------------NEW----------------------------" << std::endl;
    std::cout << "content length : " << this->content_length << std::endl;
    std::cout << "content type : " << this->content_type << std::endl;
    
    
    std::cout << "you : " << this->uri << std::endl;
   
    this->status_code = "201 Created";
    // Error_BODY_GEN();
    // std::cout << "content_length : " << this->content_length << std::endl;
    
    response_generator();
    // if (check_type(this->uri) == "File")
    //     std::cout << "yay" << std::endl;
    // else if (check_type(this->uri) == "Directory")
    //     this->status_code = "501 Not Implemented";

    // uri_fix(this->location, cur_server);
}