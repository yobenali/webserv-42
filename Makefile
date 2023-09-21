NAME = Webserv

SRC = main.cpp parsing/ParsingConfig.cpp multiplexing/Multiplexing.cpp request/Request.cpp response/Response.cpp response/GET.cpp

CC = g++

CPPFLAGS = -Wall -Wextra -Werror -std=c++98 -fsanitize=address -g3

$(NAME) : $(SRC)
	$(CC) $(CPPFLAGS) $(SRC) -o $(NAME)

all : $(NAME)
clean : 
	@rm -rf $(NAME)
fclean : clean
	@rm -rf $(NAME)
re : clean fclean all

.PHONEY : all clean fclean re