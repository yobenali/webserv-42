/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   GET.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/21 20:56:03 by OMI               #+#    #+#             */
/*   Updated: 2023/10/04 19:48:32 by OMI              ###   ########.fr       */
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
    // std::string tmp;
    this->uri = cur_server.locations[this->index].redirect_path;
    if (!this->uri.empty()){
        
        this->status_code = "302 Moved Temporarely\r\n";
        this->redirect = "location: " + this->uri + "\r\n";
        response_generator();
        return 1;
    }
    else
        return 0;
         
}


int Response::size_check(ServerBlock &cur_server, req &request){

    cur_server.locations[this->index].clientMsize *= 1000000;
    if (request.temp_lenght > cur_server.locations[this->index].clientMsize){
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
    else if (!check_Method(cur_server, request)){
        this->status_code = "405 Method Not Allowed\r\n";
        response_generator();
        // return;
    }

    else if (cur_server.locations[this->index].redirect_path.size() > 0){
        loc_fix(cur_server);
    }
    
    else {

        if (tmp.find(".php") != std::string::npos){
            initEnv(cur_server, request);
        }
        else {
            if (check_type(this->fixed_uri) == "File"){
                file_handler(this->fixed_uri, cur_server);
            }
            else if (check_type(this->fixed_uri) == "Directory"){
                dir_handler(this->fixed_uri, cur_server);
            }
            else {
                this->status_code = "404 Not Found\r\n";
                response_generator();
                return;
            }
            response_generator();
        }
    } 
}