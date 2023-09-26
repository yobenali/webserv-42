#include "../Includes/Parsing.hpp"

bool isPathValid(const char* path) {
    std::ifstream file(path);
    return file.good();
}

void CheckCgi(std::vector<std::string> &tmpV)
{
	long unsigned int i = 0;
	bool py = false;
	bool php = false;
	while (i < tmpV.size())
	{
		if (tmpV.size() > 2) {
			std::cerr << "Error in cgi_exec1" << std::endl;
			std::exit(1);
		}
		if (tmpV[i] == ".py") {
			if (py) {
				std::cerr << "Error in cgi_exec3" << std::endl;
				std::exit(1);
			}
			py = true;
		}
		else if (tmpV[i] == ".php") {
			if (php) {
				std::cerr << "Error in cgi_exec5" << std::endl;
				std::exit(1);
			}
			php = true;
		}
		else {
			std::cerr << "Error in cgi_exec6" << std::endl;
			std::exit(1);
		}
		i++;
	}
}

LocationBlock::LocationBlock(const LocationBlock &obj)
{
	this->autoindex = obj.autoindex;
	this->path = obj.path;
	this->index = obj.index;
	this->root = obj.root;
	this->methods = obj.methods;
	this->cgi_path = obj.cgi_path;
	this->cgi_exec = obj.cgi_exec;
	this->upload_path = obj.upload_path;
	this->redirect_path = obj.redirect_path;
	this->clientMsize = obj.clientMsize;
}

LocationBlock &LocationBlock::operator=(const LocationBlock &obj)
{
	this->autoindex = obj.autoindex;
	this->path = obj.path;
	this->index = obj.index;
	this->root = obj.root;
	this->methods = obj.methods;
	this->cgi_path = obj.cgi_path;
	this->cgi_exec = obj.cgi_exec;
	this->upload_path = obj.upload_path;
	this->redirect_path = obj.redirect_path;
	this->clientMsize = obj.clientMsize;
	return (*this);
}

ServerBlock::ServerBlock(const ServerBlock &obj)
{
	this->sockfd = obj.sockfd;
	this->listen_ports = obj.listen_ports;
	this->port = obj.port;
	this->server_name = obj.server_name;
	this->host = obj.host;
	this->error_path = obj.error_path;
	this->error_page = obj.error_page;
	this->locations = obj.locations;
	this->loc_size = obj.loc_size;
}

ServerBlock &ServerBlock::operator=(const ServerBlock &obj)
{
	this->sockfd = obj.sockfd;
	this->listen_ports = obj.listen_ports;
	this->port = obj.port;
	this->server_name = obj.server_name;
	this->host = obj.host;
	this->error_path = obj.error_path;
	this->error_page = obj.error_page;
	this->locations = obj.locations;
	this->loc_size = obj.loc_size;
	return (*this);
}

Servers::Servers(const Servers &obj)
{
	this->server_list = obj.getServers();
}

Servers &Servers::operator=(const Servers &obj)
{
	this->server_list = obj.getServers();
	return (*this);
}

std::vector<ServerBlock> Servers::getServers(void) const
{
	return (this->server_list);
}

void CheckPages(std::vector<std::string> &tmp)
{
	if (tmp.size() == 2) {
		std::cerr << "Invalide Error Pages" << std::endl;
		exit(1);
	} 
	for (long unsigned int i = 1; i < tmp.size() - 1; i++){
		if (tmp[i] != "400" && tmp[i] != "403" && tmp[i] != "404" && tmp[i] != "501" && tmp[i] != "413" && tmp[i] != "405")
		{
			std::cerr << "Invalide Error Pages" << std::endl;
			exit(1);
		}
	}
	long unsigned int i = 1;
	while (i < tmp.size() - 1)
	{
		long unsigned int j = i + 1;
		while (j < tmp.size() - 1)
		{
			if (tmp[i] == tmp[j])
			{
				std::cerr << "Invalide Error Pages" << std::endl;
				exit(1);
			}
			j++;
		}
		i++;
	}
}

void CheckMethods(std::vector<std::string> &methods)
{
	long unsigned int i = 0;
	bool get = false;
	bool post = false;
	bool del = false;
	if (methods.size() > 3){
		std::cerr << "Error in methods" << std::endl;
		std::exit(1);
	}	
	while (i < methods.size())
	{
		if (!(methods[i] == "GET") && !(methods[i] == "POST") && !(methods[i] == "DELETE")){
			std::cerr << "Error in methods" << std::endl;
			std::exit(1);
		}

		if (methods[i] == "GET"){
			if (get) {
				std::cerr << "Error in methods" << std::endl;
				std::exit(1);
			}
			get = true;
		}
		else if (methods[i] == "POST"){
			if (post) {
				std::cerr << "Error in methods" << std::endl;
				std::exit(1);
			}
			post = true;
		}
		else if (methods[i] == "DELETE") {
			if (del){
				std::cerr << "Error in methods" << std::endl;
				std::exit(1);
			}
			del = true;
		}
		i++;
	}
}

int	CheckFile(char** av)
{

    int nb = 0;
	std::ifstream configFile(av[1]);
    std::string line;
    while (std::getline(configFile, line)) {
		if (line.find("#") != std::string::npos){
            line.clear();
     	    continue;
        }
        if (line.find("{") != std::string::npos)
            nb++;
        else if (line.find("}") != std::string::npos)
            nb--;
	}
    if (nb != 0){
        std::cerr << "Invalide config file" << std::endl;
		return 1;
    }
	return 0;
}

int CheckClientBodySize(std::string str, int &nb)
{
	int i = 0;
	if (!isdigit(str[i]) && str[i] != ';') {
		std::cerr << "Invaide client_max_body_size" << std :: endl;
		std::exit(1);
	}
	while (str[i]) {
		if (!isdigit(str[i])) {
			if (str[i] != 'M' || str[i + 1] != ';'){
				std::cerr << "Invaide client_max_body_size" << std :: endl;
				std::exit(1);
			}
			break ;
		}
		i++;	
	}
	nb = atoi(str.c_str());
	std::cout << "HA NUMBER !!!!!!        " << nb << std::endl;
	if (nb != 0)
		return nb;
	return 0;
}
int CheckEndLine(std::string str)
{
	if (str[str.size() -1]== ';')
		return 1;
	return 0;
}

void    ServerBlock::Location_parsing(std::vector<std::string> &tmpS, ServerBlock &cur_server, LocationBlock &cur_location)
{
	std::vector<std::string>::iterator p_it = tmpS.begin();
	std::vector<std::string>::iterator l_it = tmpS.end();
	std::string str;
	std::string word;
	while (p_it != l_it)
	{
		if (p_it->find("#") !=std::string::npos){
			p_it++;
			continue ;
		}
		else if (p_it->find("location") != std::string::npos){
			std::string location = "location";
			char brackets = '{';
			std::istringstream locStream(*p_it);
			locStream >> location >> str >> brackets >> word;
			if (!str.empty() && !locStream){
				cur_location.path = str;
			}
			else {
				std::cerr << "Invalide location\n";
				std::exit(1);
			}
		}
		else if (p_it->find("autoindex") != std::string::npos){
			std::string index = "autoindex";
			std::string on;
			std::istringstream autoStream(*p_it);
			autoStream >> index >> on >> word;
			if (on == "on;" && !autoStream)
				cur_location.autoindex = true;
			else if (on == "off;")
				cur_location.autoindex = false;
			else {
				std::cerr << "Invalide autoindex\n";
				std::exit(1);
			}
		}
		else if (p_it->find("index") != std::string::npos){
			std::string index = "index";
			std::istringstream indexStream(*p_it);
			indexStream >> index >> str >> word;
			if (CheckEndLine(str) && !indexStream)
				cur_location.index = str.erase(str.size() - 1);
			else {
				std::cerr << "Invalide index\n";
				std::exit(1);
			}
		}
		else if (p_it->find("methods") != std::string::npos){
			std::string index = "methods";
			std::vector<std::string> methods;
			std::istringstream methodstream(*p_it);
			methodstream >> index;
			while (std::getline(methodstream, str, ' ')){
				if (!str.empty()){
					methods.push_back(str);
				}
			}
			if (CheckEndLine(str))
				methods[methods.size() - 1] = methods[methods.size() - 1].erase(methods[methods.size() - 1].size() -1);
			else {
				std::cerr << "Invalide mehods\n";
				std::exit(1);
			}
			CheckMethods(methods);
			for (long unsigned int i = 0; i < methods.size(); i++)
				cur_location.methods.push_back(methods[i]);
		}
		else if (p_it->find("root") != std::string::npos){
			std::string root = "root";
			std::istringstream rootStream(*p_it);
			rootStream >> root >> str >> word;
			if (CheckEndLine(str) && !rootStream && isPathValid(str.erase(str.size() - 1).c_str()))
				cur_location.root = str;
			else {
				std::cerr << "Invalide Root\n";
				std::exit(1);
			}
			// std::cout << "root : " << cur_location.root << std::endl;
		}
		else if (p_it->find("cgi_exec") != std::string::npos){
			std::string index = "cgi_exec";
			std::istringstream cgiStream(*p_it);
			std::vector<std::string> CgiExec;
			cgiStream >> index;
			while (std::getline(cgiStream, str, ' ')) {
				if (!str.empty())
					CgiExec.push_back(str);
			}
			CgiExec.pop_back();
			if (CheckEndLine(str))
				CgiExec.push_back(str.erase(str.size() - 1));
			else {
				std::cerr << "Invalide cgi_exec\n";
				std::exit(1);
			}
			CheckCgi(CgiExec);
			for (long unsigned int i = 0; i < CgiExec.size(); i++){
				cur_location.cgi_exec.push_back(CgiExec[i]);
			}
		}
		else if (p_it->find("cgi_path") != std::string::npos){
			std::string index = "cgi_path";
			std::istringstream pathStream(*p_it);
			pathStream >> index >> str >> word;
			if (CheckEndLine(str) && !pathStream && isPathValid(str.erase(str.size() - 1).c_str()))
				cur_location.cgi_path = str;
			else {
				std::cerr << "Invalide cgi_path\n";
				std::exit(1);
			}
		}
		else if (p_it->find("upload") != std::string::npos) {
			std::string upload = "upload";
			std::stringstream uploadStream(*p_it);
			word.clear();
			str.clear();
			uploadStream >> upload >> word >> str;
			if (!word.empty() && word[0] != ';' && !uploadStream && isPathValid(word.erase(word.size() - 1).c_str()))
				cur_location.upload_path = word;
			else {
				std::cerr << "Invaide upload path" << std::endl;
				std::exit(1);
			}
		}
		else if (p_it->find("client_max_body_size") != std::string::npos){
			int nb = 0;
			std::string max = "client_max_body_size";
			std::stringstream clientStream(*p_it);
			word.clear();
			str.clear();
			clientStream >> max >> word >> str;
			if (word[word.size() - 1] != ';' || clientStream) {
				std::cerr << "Error client_max_body_size\n";
				exit(1);
			}
			if (CheckClientBodySize(word, nb))
				cur_location.clientMsize = nb;
		}
		else if (p_it->find("return 301") != std::string::npos){
			int index = 0;
			std::string ret = "return";
			std::stringstream returnStream(*p_it);
			word.clear();
			str.clear();
			returnStream >> ret >> index >> word;
			if (!word.empty() && word[word.size() - 1] == ';' && word.size() > 1 && word.find_first_not_of(";") != std::string::npos)
				cur_location.redirect_path = word.erase(word.size() - 1);
			else {
				std::cerr << "Invaide redirect" << std::endl;
				std::exit(1);
			}
		}
		else {
			std::cout << "Invalide location block" << std::endl;
			exit(1);
		}
		p_it++;
	}
	cur_server.locations.push_back(cur_location);
	cur_location.methods.clear();
}

void	Servers::Server_parsing(std::vector<std::string> &tmpV, Servers &server, ServerBlock &cur_server)
{
	std::vector<std::string>::iterator p_it = tmpV.begin();
    std::vector<std::string>::iterator l_it = tmpV.end();
	std::string str;
    std::string word;
	// for(size_t i = 0; i < tmpV.size(); i++)
	// {
	// 	std::cout << tmpV[i] << std::endl;
		
	// }
	cur_server.sockfd = -1;
	while (p_it != l_it)
	{
		if (p_it->find("server {") != std::string::npos);
		else if (p_it->find("#") !=std::string::npos){
			p_it++;
			continue ;
		}
		else if (p_it->find("listen") != std::string::npos){
            long p_num;
            std::string port = "listen";
            std::istringstream listenStrem(*p_it);
			word.clear();
			listenStrem >> port >> word >> str;
			if (CheckEndLine(word))
				word = word.erase(word.size() - 1);
			else {
				std::cerr << "Invalide listen port\n";
				std::exit(1);	
			}
			p_num = atoi(word.c_str());
			if ((p_num < 1024 && p_num > 65535) || listenStrem){
				std::cerr << "Invalide listen port\n";
				std::exit(1);	
			}
			cur_server.listen_ports = p_num;
			cur_server.port = word;
        }
		else if (p_it->find("server_name") != std::string::npos){
                std::string s_name = "server_name";
                std::istringstream ServerStream(*p_it);
				ServerStream >> s_name >> str >> word;
				if (ServerStream){
					std::cerr << "Invalide host\n";
					exit(1);
				}
				if (CheckEndLine(str) && str[0] != ';')
					cur_server.server_name = str.erase(str.size() - 1);
				else {
					std::cerr << "Invalide server_name\n";
					exit(1);
				}
		}
        else if (p_it->find("host") != std::string::npos){
                std::string h_name = "host";
                std::istringstream hostStream(*p_it);
				hostStream >> h_name >> str >> word;
				if (hostStream){
					std::cerr << "Invalide host\n";
					exit(1);
				}
				if (CheckEndLine(str) && str[0] != ';')
					cur_server.host = str.erase(str.size() - 1);
				else {
					std::cerr << "Invalide host\n";
					exit(1);
				}
        }
        else if (p_it->find("error_page") != std::string::npos){
                std::string error = "error_page";
				std::vector<std::string> tmp;
				std::istringstream errorStream(*p_it);
				while (std::getline(errorStream, word, ' ')){
					if (!word.empty()){
						tmp.push_back(word);
					}
				}
				CheckPages(tmp);
				char *ptr;
				long ntmp;
                for (long unsigned int i = 0; i < tmp.size() - 1; i++){
					if (tmp[i] == error)
						continue ;
					ntmp = std::strtol(tmp[i].c_str(), &ptr, 10);
					if (*ptr != '\0' || (ntmp < 400 && ntmp > 501)){
						std::cerr << "Invalide Error pages\n";
						std::exit(1);	
					}
					cur_server.error_page.push_back(ntmp);
				}
				str = tmp[tmp.size() - 1];
				if (CheckEndLine(str) && str[0] != ';' && isPathValid(tmp[tmp.size() -1].erase(tmp[tmp.size() - 1].size() - 1).c_str()))
					cur_server.error_path = tmp[tmp.size() -1].erase(tmp[tmp.size() - 1].size() - 1);
				else {
					std::cerr << "Invalide Error pages\n";
					std::exit(1);
				}
        }
        else if (p_it->find("location") != std::string::npos){
    		LocationBlock cur_location;
            std::vector<std::string> tmpS;
            while ((*p_it).find("}") == std::string::npos){
				// std::cout << "|" << *p_it << "|" << std::endl;
                tmpS.push_back(*p_it);
                p_it++;
            }
            cur_server.Location_parsing(tmpS, cur_server, cur_location);
			tmpS.clear();
        }
		else {
			if (p_it->find("}") != std::string::npos);
			else {
				// std::cout << "shit" << *p_it << std::endl;

				std::cout << "Invalide server block" << std::endl;
				exit(1);
			}
		}
		p_it++;

    }
	// std::cout << "shit >>>>>>>>>>>>>>>>>>>>>>>>>." << std::endl; 
		cur_server.loc_size = cur_server.locations.size();
		// std::cout << "loc_size : " << server.loc_size << std::endl;
	std::vector<ServerBlock> sl = server.server_list;
	// std::cout << sl.size() << " <<< \n";
	for (long unsigned int i = 0; i < sl.size(); i++)
	{
	// 	for (long unsigned int j = 0; j < sl[i].locations.size(); j++)
	// 	{
	// 		if ((sl[i].locations[j].index.empty() && !sl[i].locations[j].autoindex) || (!sl[i].locations[j].index.empty() && sl[i].locations[j].autoindex)){
	// 			std::cout << "Invalide indexing" << std::endl;
	// 			exit(1);
	// 		}
	// 	}
		std::cout << "inedx value : >>>>>>>>> " << sl.size() << std::endl;
		if (sl.size() > 2 && sl[i].listen_ports == cur_server.listen_ports && sl[i].host == cur_server.host){
			if (sl[i].server_name == cur_server.server_name){
				// std::cout << sl[i].server_name << " " << cur_server.server_name << std::endl;
				std::cout << "Invalide conf file  <<" << std::endl;
				exit(1);
			}
		}
	}
	server.server_list.push_back(cur_server);
	cur_server.error_page.clear();
}