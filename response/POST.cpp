/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   POST.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: OMI <mcharouh@student.1337.ma>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/21 22:20:15 by OMI               #+#    #+#             */
/*   Updated: 2023/09/21 22:39:24 by OMI              ###   ########.fr       */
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
    selectUP_location(cur_server);
    
    // uri_fix(this->location, cur_server);
}