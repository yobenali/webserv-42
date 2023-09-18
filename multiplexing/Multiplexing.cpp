#include "../Includes/Multiplexing.hpp"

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
	int optval;
	int socket_listen;
	struct addrinfo hints;
	std::memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;
	struct addrinfo *bind_address;
	getaddrinfo(host, port, &hints, &bind_address);
	socket_listen = socket(bind_address->ai_family, bind_address->ai_socktype, bind_address->ai_protocol);
	fcntl(socket_listen, F_SETFL, O_NONBLOCK, FD_CLOEXEC);
    setsockopt(socket_listen, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));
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
std::string Multiplexing::buffer_append(ClientBlock &client)
{
	std::string buffer;
	char *buf = new char[10000];
	int re;
	while (1)
	{
		re = recv(client.socket, buf, 10000, 0);
		if (re < 0)
			break ;
		buf[re] = '\0';
		buffer.append(buf);
		if (re == 0)
			break ;
	}
	return (buffer);
}

void Multiplexing::Start(Servers &server, ClientBlock &client)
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
		for (long unsigned int i = 0; i < nfds ; i++) {
			if (fds[i].fd != -1 && fds[i].revents != 0){
				//std::cout << re << std::endl;
				if (fds[i].revents & POLLIN)
				{
				
					if (CheckFds(fds[i].fd, server))
					{
						client.socket = accept(fds[i].fd, (struct sockaddr *) &(client.addr), &(client.addr_len));
						AddSocket(client.socket);
						std::cout << "new request " << std::endl;
						SetEvents(client.socket, POLLIN);
					}
					else {
						//mehdi aji
						// char *buffer = new char[10000];
						std::string buffer = buffer_append(client);
						// std::cout << " buffer  :  "  << buffer << std::endl;
						// recv(client.socket, buffer, 1000, 0);
						// if (recv(client.socket, buffer, 1000, MSG_DONTWAIT) < 0){
						// 	// I need to create a method that takes the buffer and appends it to a string and then returns the string for the request to take place.
						// 	// things to take notice of : need to append the buffer to the string and then check for the carriage return to not lose any extra data.
						// 	// store the body in a seperate file no need to store it in the request class.
							
						// 	std::cout << "errrr---------------------------" << std::endl;			
						// 	exit(10);
						// }
						// req(req(buffer, server));
						// std::cout << buffer << std::endl;
						req(buffer, server.server_list[server.index_server]);
						std::cout << re << std::endl;
						// re--;
						// 
						SetEvents(client.socket, POLLOUT);

					}

				}
				else if (fds[i].revents & POLLOUT)
				{
					// std::cout << "we are here +++++++++++++++++++++++++++++++++++++++++++" <<std::endl;
					client.body = "HTTP/1.1 200 OK\r\n"
									"Accept: */*\r\n"
									"Accept-Encoding: gzip, deflate, br\r\n"
									"Connection: keep-alive\r\n"
									"Content-Length: 313\r\n"
									"Content-Type: text/html\r\n"
									"Host: localhost:8081\r\n"
									"Postman-Token: 214f192d-8588-43cd-a5e6-1fb707951073\r\n"
									"Transfer-Encoding: image/gif\r\n"
									"User-Agent: PostmanRuntime/7.33.0\r\n"
									"\r\n"
									"<!DOCTYPE html>\r\n"
									"<html>\r\n"
									"<head>\r\n"
									"    <title>Sample HTML Page</title>\r\n"
									"</head>\r\n"
									"<body>\r\n"
									"    <h1>Welcome to My Webpage</h1>\r\n"
									"    <p>This is a sample HTML page.</p>\r\n"
									"    <ul>\r\n"
									"        <li>Item 1</li>\r\n"
									"        <li>Item 2</li>\r\n"
									"        <li>Item 3</li>\r\n"
									"    </ul>\r\n"
									"    <p>Thank you for visiting!</p>\r\n"
									"</body>\r\n"
									"</html>\r\n";

					send(client.socket, client.body.c_str(), client.body.size(), 0);
					// SetEvents(client.socket, POLLIN);
				}
			}	
		}
	}
}
