/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   GET.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/21 20:56:03 by OMI               #+#    #+#             */
/*   Updated: 2023/09/25 23:03:36 by OMI              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/Response.hpp"

int Response::check_Method(ServerBlock &cur_server, req &req){
    if (cur_server.locations[this->index].methods.size() == 0)
        printf("-----------no methods-------------\n");
    else if (cur_server.locations[this->index].methods.size() > 0){
        for (size_t i = 0; i < cur_server.locations[this->index].methods.size(); i++){
            if (cur_server.locations[this->index].methods[i] == req.method){
                printf("-----------method found-------------\n");
            }
        }
        this->status_code = "405 Method Not Allowed\r\n";
        // Error_BODY_GEN();
        response_generator();
        return 0;
    }
    (void) req;
    return 1;
}



void Response::GET(ServerBlock &cur_server, req &request){
    // if (this->status_code == "405 Method Not Allowed\r\n"){
    //     // Error_BODY_GEN();
    //     response_generator();
    // }
    // std::cout << "1st : size : " << cur_server.locations.size() << std::endl;
    // std::cout << cur_server.server_name << std::endl;'
    // std::cout << "first :" << this->uri << std::endl;
    // std::cout << "-----------" << this->uri << std::endl;
    // std::cout << "PRE REQUESTED  : " << this->uri << std::endl;
    std::string tmp;
    loc_match(this->uri, cur_server);
    if (!check_Method(cur_server, request)){
        std::cout << "you got here" << std::endl;
        return ;
    }
    else {
    // std::cout << "location : " << this->location << std::endl;
        uri_fix(this->location, cur_server);
        tmp = this->uri;

        if (tmp.find(".php") != std::string::npos){
            initEnv(cur_server, request);
            // return ;
        }
        
        // std::cout << "new_location : " << this->fixed_uri << std::endl;
        
        
        // std::cout << "index : " << cur_server.server_name << std::endl;
        // std::cout << this->uri << std::endl;
        // std::cout << check_type() << std::endl;
        else {
            if (check_type(this->fixed_uri) == "File"){
                std::cout << "File" << std::endl;
            file_handler(this->fixed_uri, cur_server);
            }
            else if (check_type(this->fixed_uri) == "Directory")
            dir_handler(this->fixed_uri, cur_server);
            else {
                this->status_code = "404 Not Found\r\n";
                // Error_BODY_GEN();
                // std::cout << "File Not Found" << std::endl;
            }
            response_generator();
        }
    }
    // parse_uri();

    //if the uri is not found in root get_requesed_respuce return 404
    //if uri is found get_resource_type return the type of the resource
    //if res is dir check if has '/' at the end if not return 301
    //if res is dir check if has index.html if not and autoindex is off then return 403 else return 200 with autoindex page
    
    //if res is file check if location has CGI 
    
    
}