ifeq ($(HOSTTYPE),)
	HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif

NAME	= libft_malloc_$(HOSTTYPE).so
LINK	= libft_malloc.so

CC		= cc
CFLAGS	= -Wall -Wextra -Werror -fPIC -Iinclude

SRCS	= src/malloc.c \
		  src/free.c \
		  src/realloc.c \
		  src/extras.c \
		  src/zone.c \
		  src/block.c \
		  src/show_alloc_mem.c \
		  src/utils.c
OBJS	= $(SRCS:src/%.c=obj/%.o)

all: $(LINK)

$(LINK): $(NAME)
	ln -sf $(NAME) $(LINK)

$(NAME): $(OBJS)
	$(CC) -shared -Wl,-Bsymbolic -o $(NAME) $(OBJS) -lpthread

obj/%.o: src/%.c include/malloc.h
	@mkdir -p obj
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LINK)
	$(CC) -w -fno-builtin test/test.c -o test/test -L. -lft_malloc
	LD_LIBRARY_PATH=. ./test/test

clean:
	rm -rf obj

fclean: clean
	rm -f $(NAME) $(LINK) test/test

re: fclean all

.PHONY: all test clean fclean re
