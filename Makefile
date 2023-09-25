NAME = Webserv

SRC = main.cpp parsing/ParsingConfig.cpp multiplexing/Multiplexing.cpp request/Request.cpp response/Response.cpp response/GET.cpp response/POST.cpp response/DELETE.cpp

CC = g++

CPPFLAGS = -Wall -Wextra -Werror -std=c++98  -g3 -fsanitize=address

$(NAME) : $(SRC)
	$(CC) $(CPPFLAGS) $(SRC) -o $(NAME)

all : $(NAME)
clean : 
	@rm -rf $(NAME)
fclean : clean
	@rm -rf $(NAME)
re : clean fclean all

.PHONEY : all clean fclean re