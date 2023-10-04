/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DELETE.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/25 07:47:51 by OMI               #+#    #+#             */
/*   Updated: 2023/10/04 19:48:47 by OMI              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Includes/Response.hpp"

void Response::DELETE(ServerBlock &cur_server, req &request){
    (void) request;
    loc_match(this->uri, cur_server);
    uri_fix(this->location, cur_server);
    
    
    std::ifstream file(this->fixed_uri.c_str());
    if (file.good()){
        unlink(this->fixed_uri.c_str());
        this->status_code = "204 No Content\r\n";
        this->content_type = "text/html";
        response_generator();
        
    }
    else {
        this->status_code = "404 Not Found\r\n";
        this->content_type = "text/html";
        response_generator();
    }
}