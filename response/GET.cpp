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






void Response::GET(ServerBlock &cur_server, req &request){
    // std::cout << "1st : size : " << cur_server.locations.size() << std::endl;
    // std::cout << cur_server.server_name << std::endl;'
    // std::cout << "first :" << this->uri << std::endl;
    // std::cout << "-----------" << this->uri << std::endl;
    std::cout << "PRE REQUESTED  : " << std::endl;
    (void) request;
    std::string tmp;
    loc_match(this->uri, cur_server);
    uri_fix(this->location, cur_server);
    tmp = this->uri;
    // if (!strcmp(strrchr(cur_server.locations[this->index].cgi_path.c_str(), '/') + 1, "php-cgi"))
    if (tmp.find(".php") != std::string::npos){
        initEnv(cur_server, request);
        // return ;
    }
        // std::cout << cur_server.locations[this->index].cgi_path << "tahts the path >>>>>> " << this->uri << "and thats the uri" << std::endl; 
    // i need to check if the request uri is a cgi and check the availblity of its path
    // std::cout << "location : " << this->location << std::endl;
    // std::cout << "new_location : " << this->fixed_uri << std::endl;
    // std::cout << this->uri << ":: that the location " << std::endl;
    
    
    // std::cout << "index : " << cur_server.server_name << std::endl;
    // std::cout << this->uri << std::endl;
    // std::cout << check_type() << std::endl;
    else
    {
        if (check_type(this->fixed_uri) == "File"){
            std::cout << "File" << std::endl;
           file_handler(this->fixed_uri, cur_server);
           }
        else if (check_type(this->fixed_uri) == "Directory")
          dir_handler(this->fixed_uri, cur_server);
        else
            std::cout << "File Not Found" << std::endl;
        response_generator(); 
    }
    
    // parse_uri();

    //if the uri is not found in root get_requesed_respuce return 404
    //if uri is found get_resource_type return the type of the resource
    //if res is dir check if has '/' at the end if not return 301
    //if res is dir check if has index.html if not and autoindex is off then return 403 else return 200 with autoindex page
    
    //if res is file check if location has CGI 
    
    
}