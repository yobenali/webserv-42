#ifndef MULTIPLEXING_HPP
# define MULTIPLEXING_HPP
#include "../Includes/Parsing.hpp"
#include "../Includes/Request.hpp"
#include "../Includes/Response.hpp"
#include <map>
#include <poll.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>

// class Response;
// class req;

class ClientBlock {
	public:
		socklen_t addr_len;
		struct sockaddr_storage addr;
		int socket;
		std::string body;
		req request;
		Response response;

};

class Multiplexing {
	public:
		struct pollfd *fds;
		nfds_t nfds;
		std::vector<int> fdSockets;
		std::map<int, ClientBlock> clientMap;
		Multiplexing();
		Multiplexing(const Multiplexing &obj); 
		Multiplexing &operator=(const Multiplexing &obj); 
		~Multiplexing(); 
		int CreatSocket(const char* host, const char *port);
		void Start(Servers &server);
		void AddSocket(int fd);
		void RemoveSocket(int fd); 
		void SetEvents(int fd, int event);
		bool CheckFds(int fd, Servers &server);
		std::string buffer_append(ClientBlock &client);

};

#endif