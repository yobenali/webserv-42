/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   GET.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/21 20:56:03 by OMI               #+#    #+#             */
/*   Updated: 2023/09/26 13:31:54 by OMI              ###   ########.fr       */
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


int Response::size_check(ServerBlock &cur_server, req &request){

    std::cout << "CLIENT BEFORE -------------> " << cur_server.locations[this->index].clientMsize << std::endl;
    cur_server.locations[this->index].clientMsize *= 1000000;
    std::cout << "CLIENT -------------> " << cur_server.locations[this->index].clientMsize << std::endl;
    if (request.temp_lenght > cur_server.locations[this->index].clientMsize){
        std::cout << "---------------TA FIN GHADI A WLD L3BD!!---------------------" << std::endl;
        this->status_code = "413 Request Entity Too Large\r\n";
        return 1;
    }
    return 0;
}
    

void Response::GET(ServerBlock &cur_server, req &request){


    std::string tmp = this->uri;
    loc_match(this->uri, cur_server);
    uri_fix(this->location, cur_server);
    if (size_check(cur_server, request)){
        this->status_code = "413 Request Entity Too Large\r\n";
        response_generator();
        return;
    }
    // std::cout << "this is ------------->" << this->fixed_uri << std::endl;
    else if (!check_Method(cur_server, request)){
        this->status_code = "405 Method Not Allowed\r\n";
        response_generator();
        // return;
    }

    else if (cur_server.locations[this->index].redirect_path.size() > 0){
        std::cout << "you got here at some point" << std::endl;
        loc_fix(cur_server);
    }
    
    else {
        std::cout << "LAST ELSE" << std::endl;
    // std::cout << "location : " << this->location << std::endl;
        // uri_fix(this->location, cur_server);

        if (tmp.find(".php") != std::string::npos){
            initEnv(cur_server, request);
            std::cout << "PHP" << std::endl;
            // return ;
        }
        else {
            std::cout << "NOT PHP" << std::endl;
            if (check_type(this->fixed_uri) == "File"){
                std::cout << "File" << std::endl;
                file_handler(this->fixed_uri, cur_server);
            }
            else if (check_type(this->fixed_uri) == "Directory"){
                std::cout << "-----Directory--------" << std::endl;
                dir_handler(this->fixed_uri, cur_server);
            }
            else {
                std::cout << "-----Not Found--------" << std::endl;
                this->status_code = "404 Not Found\r\n";
                response_generator();
                return;
            }
            response_generator();
        }
    } 
}