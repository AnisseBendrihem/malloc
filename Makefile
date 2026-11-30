ifeq ($(HOSTTYPE),)
	HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif

NAME	= libft_malloc_$(HOSTTYPE).so
LINK	= libft_malloc.so
LIBFT	= libft/libft.a

CC		= cc
CFLAGS	= -Wall -Wextra -Werror -fPIC -Iinclude -Ilibft

SRCS	= src/malloc.c \
		  src/free.c \
		  src/realloc.c \
		  src/extras.c \
		  src/zone.c \
		  src/block.c \
		  src/show_alloc_mem.c \
		  src/show_alloc_mem_ex.c \
		  src/debug.c \
		  src/utils.c
OBJS	= $(SRCS:src/%.c=obj/%.o)

all: $(LINK)

$(LINK): $(NAME)
	ln -sf $(NAME) $(LINK)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) -shared -Wl,-Bsymbolic -o $(NAME) $(OBJS) $(LIBFT) -lpthread

# la libft est compiler avec -fPIC sinon on peut pas la mettre dans un .so
$(LIBFT):
	$(MAKE) -C libft CFLAGS="-Wall -Wextra -Werror -fPIC"

obj/%.o: src/%.c include/malloc.h
	@mkdir -p obj
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LINK)
	$(CC) -w -fno-builtin test/test.c -o test/test -L. -lft_malloc
	LD_LIBRARY_PATH=. ./test/test

clean:
	$(MAKE) -C libft clean
	rm -rf obj

fclean: clean
	$(MAKE) -C libft fclean
	rm -f $(NAME) $(LINK) test/test

re: fclean all

.PHONY: all test clean fclean re
