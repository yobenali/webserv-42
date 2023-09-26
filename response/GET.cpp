/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   GET.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/21 20:56:03 by OMI               #+#    #+#             */
/*   Updated: 2023/09/26 10:05:26 by OMI              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/Response.hpp"

int Response::check_Method(ServerBlock &cur_server, req &req){
    (void) req;
    if (cur_server.locations[this->index].methods.size() == 0)
        return 1;
    else if (cur_server.locations[this->index].methods.size() > 0){
        for (size_t i = 0; i < cur_server.locations[this->index].methods.size(); i++){
            if (cur_server.locations[this->index].methods[i] == req.method){
                return 1;
            }
        }
    }
    return 0;
}


int Response::loc_fix(ServerBlock &cur_server){
    std::cout << "FIX LOCATION" << std::endl;
    // std::string tmp;
    this->uri = cur_server.locations[this->index].redirect_path;
    std::cout << "redirect_path : " << this->uri << std::endl;  
    if (!this->uri.empty()){
        
        this->status_code = "302 Moved Temporarely\r\n";
        this->redirect = "location: " + this->uri + "\r\n";
        response_generator();
        std::cout << "------REDIR-----\n" << this->redirect << std::endl;
        return 1;
    }
    else
        return 0;
         
}


void Response::GET(ServerBlock &cur_server, req &request){

    std::string tmp = this->uri;
    loc_match(this->uri, cur_server);
    uri_fix(this->location, cur_server);
    // std::cout << "this is ------------->" << this->fixed_uri << std::endl;
    if (!check_Method(cur_server, request)){
        this->status_code = "405 Method Not Allowed\r\n";
        response_generator();
        // return;
    }

    else if (cur_server.locations[this->index].redirect_path.size() > 0){
        std::cout << "you got here at some point" << std::endl;
        loc_fix(cur_server);
    }
    
    else {
    // std::cout << "location : " << this->location << std::endl;
        // uri_fix(this->location, cur_server);

        if (tmp.find(".php") != std::string::npos){
            initEnv(cur_server, request);
            std::cout << "PHP" << std::endl;
            // return ;
        }
        
        else {
            if (check_type(this->fixed_uri) == "File"){
                std::cout << "File" << std::endl;
                file_handler(this->fixed_uri, cur_server);
            }
            else if (check_type(this->fixed_uri) == "Directory"){
                std::cout << "-----Directory--------" << std::endl;
                dir_handler(this->fixed_uri, cur_server);
            }
            else if (check_type(this->fixed_uri) == "Not Found") {
                this->status_code = "404 Not Found\r\n";
                // Error_BODY_GEN();
                // std::cout << "File Not Found" << std::endl;
            }
            response_generator();
        }
    } 
}