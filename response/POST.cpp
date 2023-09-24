/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   POST.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/21 22:20:15 by OMI               #+#    #+#             */
/*   Updated: 2023/09/24 08:10:37 by OMI              ###   ########.fr       */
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

void Response::POST(ServerBlock &cur_server){
    std::cout << "POST" << std::endl;
    loc_match(this->uri, cur_server);
    
    // uri_fix(this->uri, cur_server);
    
    selectUP_location(cur_server);
    std::cout << "you : " << this->uri << std::endl;
    this->UP_path.append(this->uri);
    this->UP_path += "file";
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
    this->status_code = "201 Created";
    // Error_BODY_GEN();
    this->content_length =  fileSizeStream.str();
    // std::cout << "content_length : " << this->content_length << std::endl;
    
    response_generator();
    // if (check_type(this->uri) == "File")
    //     std::cout << "yay" << std::endl;
    // else if (check_type(this->uri) == "Directory")
    //     this->status_code = "501 Not Implemented";

    // uri_fix(this->location, cur_server);
}