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
// std::string Multiplexing::buffer_append(ClientBlock &client)
// {
// 	std::cout << "buffer append" << std::endl;
// 	//YAha? btw i still havent fixed this issue, ram thing took my time 
// 	std::string buffer;
// 	char buf[102400];
// 	int re;
	
// 	re = recv(client.socket, buf, 1024, 0);
// 		if (re <= 0) //drop the client 
// 			return "";
// 		//So what should i do here?
// 		if (strstr(buf, "\r\n\r\n") == NULL)
// 			std::cout << "no carriage return" << std::endl;
// 		buffer.append(buf,re);
// 		//handle the buffer for the body as a char * 
// 		//reading and appending should be seperate
// 		if (buffer.find("\r\n\r\n") == std::string::npos){
// 			return (buffer);
// 			std::cout << "buffer : \n " << buffer << std::endl;
// 		}
// 	return (buffer);
// //IT DOES (approx 200MB/sec) kinda yeah, btw u dropping lot of vocal frames
// }
void Multiplexing::Start(Servers &server)
{
	int re;
	std::vector<ServerBlock> &ll = server.server_list;
	for (long unsigned int x = 0; x < ll.size(); x++){
        // std::cout << ll[x].host << " " << ll[x].port << std::endl;
		ll[x].sockfd = CreatSocket(ll[x].host.c_str(), ll[x].port.c_str());
	}
	signal(SIGPIPE, SIG_IGN);
	std::cout << "Waiting for connection..." << std::endl;
	while (1)
	{
		re = poll(fds, nfds, 1000);
		// std::cout << re << std::endl;
		if (re < 0)
			continue ;
		//create a for loop to go through fds and prints the file descriptors that are ready
		// std::cout << "client map size : " << clientMap.size() << std::endl;
		// std::cout << "re : " << re << std::endl;
		// for (size_t i = 0; i < nfds; i++)
		// {
		// 	if (fds[i].fd != -1)
		// 		std::cout << "this fd is ready : " << fds[i].fd << std::endl;
		// }
		for (long unsigned int i = 0; i < nfds && re > 0; i++) {
			if (fds[i].fd != -1 && fds[i].revents != 0){
				// std::cout << "well we here, re : " << re << " " << fds[i].fd << std::endl;
				if (fds[i].revents & POLLIN)
				{
					// std::cout << "POLLIN" << std::endl;
					if (CheckFds(fds[i].fd, server))
					{
						ClientBlock client;
						client.socket = accept(fds[i].fd, (struct sockaddr *) &(client.addr), &(client.addr_len));
						clientMap[client.socket] = client;
						// std::cout << "something " << client.socket << " " << errno << std::endl;
						AddSocket(client.socket);
						// std::cout << "new request " << std::endl;
						SetEvents(client.socket, POLLIN);
						// std::cout << "POLLIN SET " << clientMap[fds[i].fd].socket << std::endl;
					}
					else {
						// std::cout << "POLLIN" << std::endl;
						// std::cout << "new request " << fds[i].fd << std::endl;
						//mehdi aji
						// char *buffer = new char[10000];
						// std::string buffer = buffer_append(clientMap[fds[i].fd]);
						//std::cout << " buffer  :  "  << buffer << std::endl;
						// recv(client.socket, buffer, 1000, 0);
						// if (recv(client.socket, buffer, 1000, MSG_DONTWAIT) < 0){
						// 	// I need to create a method that takes the buffer and appends it to a string and then returns the string for the request to take place.
						// 	// things to take notice of : need to append the buffer to the string and then check for the carriage return to not lose any extra data.
						// 	// store the body in a seperate file no need to store it in the request class.

						clientMap[fds[i].fd].request.init(server.server_list[server.index_server], clientMap[fds[i].fd]);
						
						
						if (clientMap[fds[i].fd].socket == -1) {
							clientMap.erase(fds[i].fd);
							RemoveSocket(fds[i].fd);
							continue ;
						}
						// 	std::cout << "errrr---------------------------" << std::endl;			
						// 	exit(10);
						// }
						// req(req(buffer, server));
						// std::cout << buffer << std::endl;
						// req req(buffer, server.server_list[server.index_server]);
						// std::cout << re << std::endl;
						// re--;

						// std::cout << "your flag == " << cur_server.flag << std::endl;
						// exit(10);
						// std::cout << "FLAG =  " << clientMap[fds[i].fd].request.flag << std::endl;
						if (clientMap[fds[i].fd].request.flag == DONE){
							// std::cout << "your flag == 1" << std::endl;
							SetEvents(clientMap[fds[i].fd].socket, POLLOUT);
							clientMap[fds[i].fd].response = Response(server.server_list[server.index_server], clientMap[fds[i].fd].request);
						}
						// std::cout << "POLLOUT SET " << clientMap[fds[i].fd].socket << std::endl;
						// std::cout << "fds[i].fd " << fds[i].fd << std::endl;


					}

				}
				else if (fds[i].revents & POLLOUT)
				{	//NOPE , cant hear
					// std::cout << "response" << std::endl;

					// char *res = "HTTP/1.1 200 OK \r\n\r\n"; 
					// std::cout << send(clientMap[fds[i].fd].socket, clientMap[fds[i].fd].response.response_string.c_str(), clientMap[fds[i].fd].response.response_string.size(), 0) << std::endl;
					// std::cout << clientMap[fds[i].fd].response.file.c_str() << std::endl;
					// std::cout << ""
					send(clientMap[fds[i].fd].socket, clientMap[fds[i].fd].response.response_string.c_str(), clientMap[fds[i].fd].response.response_string.size(), 0);

					// send(client.socket, client.file.c_str(), client.body.size(), 0);
					// SetEvents(client.socket, POLLIN);
					if (close(fds[i].fd)) {
						std::cerr << "close() failed. (" << errno << ")" << std::endl;
						exit(1);
					}
					clientMap.erase(fds[i].fd);
					RemoveSocket(fds[i].fd);
					// exit(10);
				}
			re--;
			}	
		}
	}
}
  