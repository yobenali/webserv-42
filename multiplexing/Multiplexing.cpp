#include "../Includes/Multiplexing.hpp"

Multiplexing::Multiplexing()
{
    this->nfds = 4000;
    this->fds = new struct pollfd [nfds];
	for (long unsigned int i = 0; i < nfds; i++)
		fds[i].fd = -1;
}

Multiplexing::Multiplexing(const Multiplexing &obj)
{
    this->fds = obj.fds;
    this->nfds = obj.nfds;
}

Multiplexing &Multiplexing::operator=(const Multiplexing &obj)
{
    this->fds = obj.fds;
    this->nfds = obj.nfds;
    return (*this);
}


Multiplexing::~Multiplexing()
{
    delete [] this->fds;    
}

void Multiplexing::AddSocket(int fd)
{
	int i = 0;
	while (this->fds[i].fd != -1)
		i++;
	this->fds[i].fd = fd;
}

void Multiplexing::RemoveSocket(int fd)
{
	int i = 0;
	while (this->fds[i].fd != fd)
		i++;
	this->fds[i].fd = -1;
}

void Multiplexing::SetEvents(int fd, int event)
{
	int i = 0;
	while (this->fds[i].fd != fd)
		i++;
	this->fds[i].events = event; 
}

int Multiplexing::CreatSocket(const char* host, const char *port)
{
	struct addrinfo hints;
	std::memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;
	struct addrinfo *bind_address;
	getaddrinfo(host, port, &hints, &bind_address);
	int optval = 1;
	int socket_listen;
	socket_listen = socket(bind_address->ai_family, bind_address->ai_socktype, bind_address->ai_protocol);
	if (socket_listen < 0) {
		std::cerr << "socket() failed. (" << errno << ")" << std::endl;
		exit(1);	std::cout << "| " << host << " " << port << std::endl;
	}
 	std::cout << "Binding socket to local address...\n";
 	if (bind(socket_listen,bind_address->ai_addr, bind_address->ai_addrlen)) {
		std::cerr << "bind() failed. (" << errno << ")" << std::endl;
 		exit(1);
 	}
 	freeaddrinfo(bind_address);
	std::cout << "Listening..." << std::endl;
 	if (listen(socket_listen, 10) < 0) {
 		std::cerr << "listen() failed. (" << errno << ")" << std::endl;
 		exit(1);
 	}
    setsockopt(socket_listen, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));
	fcntl(socket_listen, F_SETFL, O_NONBLOCK, FD_CLOEXEC);
	std::cout << "Setting socket..." << std::endl;
	AddSocket(socket_listen);
	SetEvents(socket_listen, POLLIN);
	fdSockets.push_back(socket_listen);
	std::cout << "Socket created successfully" << std::endl;
	return (socket_listen);
}

bool Multiplexing::CheckFds(int fd, Servers &server)
{
	std::vector<ServerBlock> &ll = server.server_list;
	for (long unsigned int i = 0; i < ll.size(); i++){
		if (fd == ll[i].sockfd){
			server.index_server = i;
			return (true);
		}
	}
	return (false);
}

void Multiplexing::Start(Servers &server, ClientBlock &client)
{
	int re;
	std::vector<ServerBlock> &ll = server.server_list;
	for (long unsigned int x = 0; x < ll.size(); x++){
        // std::cout << ll[x].host << " " << ll[x].port << std::endl;
		ll[x].sockfd = CreatSocket(ll[x].host.c_str(), ll[x].port.c_str());
	}
	std::cout << "Waiting for connection..." << std::endl;
	while (1)
	{
		re = poll(fds, 1024, 1000);
		// std::cout << re << std::endl;
		if (re < 0)
			continue ;
		for (long unsigned int i = 0; i < nfds && re > 0; i++) {
			if (fds[i].fd != -1 && fds[i].revents != 0){
				//std::cout << re << std::endl;
				if (fds[i].revents & POLLIN)
				{
				
					if (CheckFds(fds[i].fd, server))
					{
						client.socket = accept(fds[i].fd, (struct sockaddr *) &(client.addr), &(client.addr_len));
						AddSocket(client.socket);
						SetEvents(client.socket, POLLIN);
					}
					else {
						//mehdi aji

						char *buffer = new char[10000];
						recv(client.socket, buffer, 1000, 0);
						if (recv(client.socket, buffer, 1000, 0) < 0)
							exit(10);
						// req(req(buffer, server));
						// std::cout << buffer << std::endl;
						req(req(buffer, server.server_list[server.index_server]));
					}
				}
				else if (fds[i].revents & POLLOUT)
				{

					
				}
			}	
		}
	}
}
