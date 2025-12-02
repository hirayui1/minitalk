CC	:= cc
FLAGS	:= -Wall -Wextra -Werror

SERVER	:= server
CLIENT	:= client

SERVER_SRC	:= server.c
CLIENT_SRC	:= client.c
LIBFT_DIR	:= libft/
LIBFT		:= $(LIBFT_DIR)/libft.a

all: $(SERVER)

$(SERVER): $(CLIENT)
	$(CC) $(FLAGS) $(SERVER_SRC) -o $(SERVER)

$(CLIENT):
	$(MAKE) -C $(LIBFT_DIR)
	$(CC) $(FLAGS) $(CLIENT_SRC) $(LIBFT) -o $(CLIENT)

clean:
	rm -f $(SERVER)
	rm -f $(CLIENT)

fclean: clean

re: fclean all

.PHONY: clean fclean re
