/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   GET.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/21 20:56:03 by OMI               #+#    #+#             */
/*   Updated: 2023/09/23 01:49:22 by OMI              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/Response.hpp"






void Response::GET(ServerBlock &cur_server){
    // std::cout << "1st : size : " << cur_server.locations.size() << std::endl;
    // std::cout << cur_server.server_name << std::endl;'
    // std::cout << "first :" << this->uri << std::endl;
    // std::cout << "-----------" << this->uri << std::endl;
    std::cout << "PRE REQUESTED  : " << this->uri << std::endl;
    loc_match(this->uri, cur_server);
    // std::cout << "location : " << this->location << std::endl;
    uri_fix(this->location, cur_server);
    // std::cout << "new_location : " << this->fixed_uri << std::endl;
    
    
    // std::cout << "index : " << cur_server.server_name << std::endl;
    // std::cout << this->uri << std::endl;
    // std::cout << check_type() << std::endl;
    if (check_type(this->fixed_uri) == "File"){
        std::cout << "File" << std::endl;
       file_handler(this->fixed_uri, cur_server);
       }
    else if (check_type(this->fixed_uri) == "Directory")
      dir_handler(this->fixed_uri, cur_server);
    else
        std::cout << "File Not Found" << std::endl;
    response_generator();
    
    // parse_uri();

    //if the uri is not found in root get_requesed_respuce return 404
    //if uri is found get_resource_type return the type of the resource
    //if res is dir check if has '/' at the end if not return 301
    //if res is dir check if has index.html if not and autoindex is off then return 403 else return 200 with autoindex page
    
    //if res is file check if location has CGI 
    
    
}