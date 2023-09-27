/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DELETE.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 07:47:51 by OMI               #+#    #+#             */
/*   Updated: 2023/09/25 10:03:45 by OMI              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/Response.hpp"

void Response::DELETE(ServerBlock &cur_server, req &request){
    (void) request;
    loc_match(this->uri, cur_server);
    uri_fix(this->location, cur_server);
    
    
    // std::cout << "location : " << this->location << std::endl;
    // std::cout << "uri : " << this->fixed_uri << std::endl;
    std::ifstream file(this->fixed_uri.c_str());
    if (file.good()){
        std::cout << "file found" << std::endl;
        unlink(this->fixed_uri.c_str());
        this->status_code = "204 No Content\r\n";
        // Error_BODY_GEN();
        this->content_type = "text/html";
        response_generator();
        
    }
    else {
        std::cout << "file not found" << std::endl;
        this->status_code = "404 Not Found\r\n";
        // Error_BODY_GEN();
        this->content_type = "text/html";
        response_generator();
    }
}