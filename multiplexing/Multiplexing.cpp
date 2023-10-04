#include "../Includes/Multiplexing.hpp"

ClientBlock::ClientBlock()
{
	this->addr_len = sizeof(this->addr);
}


Multiplexing::Multiplexing()
{
    this->nfds = 1024;
    this->fds = new struct pollfd [nfds];
	for (long unsigned int i = 0; i < nfds; i++)
		fds[i].fd = -1;
}

Multiplexing::Multiplexing(const Multiplexing &obj)
{
    this->fds = obj.fds;
    this->nfds = obj.nfds;
	this->clientMap = obj.clientMap;
}

Multiplexing &Multiplexing::operator=(const Multiplexing &obj)
{
    this->fds = obj.fds;
    this->nfds = obj.nfds;
	this->clientMap = obj.clientMap;
    return (*this);
}


Multiplexing::~Multiplexing()
{
    delete [] this->fds;    
}

void Multiplexing::AddSocket(int fd)
{
	long unsigned int i = 0;
	while (i < this->nfds && this->fds[i].fd != -1)
		i++;
	if (i < this->nfds)
		this->fds[i].fd = fd;
}

void Multiplexing::RemoveSocket(int fd)
{
	long unsigned int i = 0;
	while (i < this->nfds && this->fds[i].fd != fd)
		i++;
	if (i < this->nfds)
		this->fds[i].fd = -1;
}

void Multiplexing::SetEvents(int fd, int event)
{
	long unsigned int i = 0;
	while (i < this->nfds && this->fds[i].fd != fd)
		i++;
	if (i < this->nfds)
		this->fds[i].events = event; 
}

int Multiplexing::CreatSocket(const char* host, const char *port)
{
	int optval = 1;
	int socket_listen;
	struct addrinfo hints;
	std::memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;
	struct addrinfo *bind_address;
	getaddrinfo(host, port, &hints, &bind_address);
	socket_listen = socket(bind_address->ai_family, bind_address->ai_socktype, bind_address->ai_protocol);
    setsockopt(socket_listen, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));
	optval = 1;
    setsockopt(socket_listen, SOL_SOCKET, SO_REUSEPORT, &optval, sizeof(optval));
	if (socket_listen < 0) {
		std::cerr << "socket() failed. " << std::endl;
		exit(1);	std::cout << "| " << host << " " << port << std::endl;
	}
 	std::cout << "Binding socket to local address...\n";
 	if (bind(socket_listen,bind_address->ai_addr, bind_address->ai_addrlen)) {
		std::cerr << "bind() failed. " << std::endl;
 		exit(1);
 	}
 	freeaddrinfo(bind_address);
	std::cout << "Listening..." << std::endl;
 	if (listen(socket_listen, 10) < 0) {
 		std::cerr << "listen() failed. " << std::endl;
 		exit(1);
 	}
	std::cout << "Setting socket..." << std::endl;
	fcntl(socket_listen, F_SETFL, O_NONBLOCK, FD_CLOEXEC);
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
void Multiplexing::Start(Servers &server)
{
	int re;
	std::vector<ServerBlock> &ll = server.server_list;
	for (long unsigned int x = 0; x < ll.size(); x++){
		ll[x].sockfd = CreatSocket(ll[x].host.c_str(), ll[x].port.c_str());
	}
	signal(SIGPIPE, SIG_IGN);
	std::cout << "Waiting for connection..." << std::endl;
	while (1)
	{
		re = poll(fds, nfds, 1000);
		if (re < 0)
			continue ;
		for (long unsigned int i = 0; i < nfds && re > 0; i++) {
			if (fds[i].fd != -1 && fds[i].revents != 0){
				if (fds[i].revents & POLLIN)
				{
					if (CheckFds(fds[i].fd, server))
					{
						ClientBlock client;
						client.socket = accept(fds[i].fd, (struct sockaddr *) &(client.addr), &(client.addr_len));
						clientMap[client.socket] = client;
						AddSocket(client.socket);
						SetEvents(client.socket, POLLIN);
					}
					else {
						clientMap[fds[i].fd].request.init(server.server_list[server.index_server], clientMap[fds[i].fd]);
						
						
						if (clientMap[fds[i].fd].socket == -1) {
							clientMap.erase(fds[i].fd);
							RemoveSocket(fds[i].fd);
							continue ;
						}
						if (clientMap[fds[i].fd].request.flag == DONE){
							SetEvents(clientMap[fds[i].fd].socket, POLLOUT);
							clientMap[fds[i].fd].response = Response(server.server_list[server.index_server], clientMap[fds[i].fd].request);
						}

					}

				}
				else if (fds[i].revents & POLLOUT)
				{
					send(clientMap[fds[i].fd].socket, clientMap[fds[i].fd].response.response_string.c_str(), clientMap[fds[i].fd].response.response_string.size(), 0);

					if (close(fds[i].fd)) {
						std::cerr << "close() failed. " << std::endl;
						exit(1);
					}
					clientMap.erase(fds[i].fd);
					RemoveSocket(fds[i].fd);
				}
			re--;
			}	
		}
	}
}
  