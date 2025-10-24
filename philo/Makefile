CFLAGS = -Wall -Wextra -Werror 
CC = cc
SRC = philosophers.c parssing_data.c philo_sleep.c philo_manger.c inisial_data.c main_thread.c
OBJT = $(SRC:.c=.o)

NAME = philo

all : $(NAME)

$(NAME) : $(OBJT)
	$(CC) $(CFLAGS) $(OBJT) -o $(NAME)
%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJT) 

fclean: clean
	rm -f $(NAME)

re:	fclean all

.PHONY: clean
.SECONDARY: $(OBJT)
