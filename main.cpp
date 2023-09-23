#include "Includes/Parsing.hpp"
#include "Includes/Multiplexing.hpp"
#include "Includes/Request.hpp"

int main(int ac, char **av) 
{
	Servers server;
	ServerBlock cur_server;
    Multiplexing multiplexing;
    ClientBlock client;
    std::vector<std::string> tmpV;
    if (ac == 2)
    {
		int nb = 0;
		if (CheckFile(av))
            return 1;
    	std::ifstream configFile(av[1]);
		if (!configFile.is_open()) {
        	std::cerr << "Could not open the config file." << std::endl;
        	return 1;
    	}
        std::string line;
        while (std::getline(configFile >> std::ws, line)) {
            if (line.find("#") != std::string::npos){
                line.clear();
                continue;
            }
            if (line.find("{") != std::string::npos)
                nb++;
            else if (line.find("}") != std::string::npos)
                nb--;
            if (!line.empty())
                tmpV.push_back(line);
            if (nb == 0 && tmpV.size() != 0)
            {
                server.Server_parsing(tmpV, server, cur_server);
                cur_server.locations.clear();
                tmpV.clear();
            }
        }
        // std::cout << server.server_list.size() << std::endl;
        multiplexing.Start(server);
        std::vector<ServerBlock> ll = server.server_list;
            // std::cout << cur_server.locations.size() << std::endl;
		// for (int x = 0; x < ll.size(); x++){
        //     // std::cout << ll[x].host << " " << ll[x].port << std::endl;
		// 	CreatSocket(ll[x].host.c_str(), ll[x].port.c_str());
		// }
        // 3 function of poll and allocate the arry (add, remove, setevent);
		for(long unsigned int i = 0; i < ll.size(); i++)
		{
            std::cout << "port : " << ll[i].listen_ports << std::endl;
            std::cout << "server_name : " << ll[i].server_name << std::endl;
            std::cout << "host : " << ll[i].host << std::endl;
            std::cout << "error path : " << ll[i].error_path << std::endl;
            std::vector<int>::iterator p_it = ll[i].error_page.begin();
            std::cout << "Error pages : ";
            while (p_it != ll[i].error_page.end()){
                std::cout << *p_it << " ";
                p_it++;
            }
            std::cout << std::endl;
            std::cout << "locations : " << std::endl;
			for (long unsigned int j = 0; j < ll[i].locations.size(); j++) {
                std::cout << "  path : " << ll[i].locations[j].path << std::endl;
                std::cout << "  index : " << ll[i].locations[j].index << std::endl;
                std::cout << "  root : " << ll[i].locations[j].root << std::endl;
                std::cout << "  auto : " << ll[i].locations[j].autoindex << std::endl;
                std::cout << "  upload path : " << ll[i].locations[j].upload_path << std::endl;
                std::cout << "  redirect path : " << ll[i].locations[j].redirect_path << std::endl;
                std::cout << "Exec : ";
                std::vector<std::string> Cgi = ll[i].locations[j].cgi_exec;
                for (long unsigned int y = 0; y < Cgi.size(); y++)
                    std::cout << Cgi[y] << " ";
                std::cout << std::endl;
                std::cout << "  cgi path : " << ll[i].locations[j].cgi_path << std::endl;
                std::vector<std::string> methods = ll[i].locations[j].methods;
                std::cout << "methods : ";
                for (long unsigned int k = 0; k < methods.size(); k++) {
                    std::cout << methods[k] << " ";
                }
                std::cout << std::endl;
                methods.clear();
            }
            std::cout << "-------------------------------------------------------" << std::endl;
		}
    }
    else {
    // std::string request = "GET /home/omi/Desktop/42/webserv/web-serv/tmp_loc/text.txt/ HTTP/1.1\r\nContent-Length: 473\r\nTransfer-Encoding: chunked\r\nHost: localhost\r\nUser-Agent: Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/90.0.4430.212 Safari/537.36\r\nAccept: text/html,application/xhtml+xml,application/xml;q=0.9,image/webp,image/apng,/;q=0.8\r\nAccept-Language: en-US,en;q=0.9\r\nAuthorization: Bearer abcdef1234567890\r\nCache-Control: max-age=0\r\n\r\n";
    // req req(request);
    // std::cout << "method : " << req.method << std::endl;
    std::cerr << "Invalid Input" << std::endl;}
    return 0;
}