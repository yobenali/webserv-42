#ifndef MULTIPLEXING_HPP
# define MULTIPLEXING_HPP
#include "../Includes/Parsing.hpp"
#include "../Includes/Request.hpp"
#include <poll.h>

class ClientBlock {
	public:
		socklen_t addr_len;
		struct sockaddr_storage addr;
		int socket;
};

class Multiplexing {
	public:
		struct pollfd *fds;
		nfds_t nfds;
		std::vector<int> fdSockets;
		Multiplexing();
		Multiplexing(const Multiplexing &obj); 
		Multiplexing &operator=(const Multiplexing &obj); 
		~Multiplexing(); 
		int CreatSocket(const char* host, const char *port);
		void Start(Servers &server, ClientBlock &client, ServerBlock &cur_server);
		void AddSocket(int fd);
		void RemoveSocket(int fd); 
		void SetEvents(int fd, int event);
		bool CheckFds(int fd, Servers &server);
};

#endif