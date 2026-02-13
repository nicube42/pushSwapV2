NAME		= push_swap
BONUS_NAME	= checker

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
IFLAGS		= -I includes -I libft/includes

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libftprintf.a

SRC_DIR		= srcs
OBJ_DIR		= objs

SRCS		= main.c parsing.c stack_init.c stack_utils.c \
			  ops_swap.c ops_push.c ops_rotate.c ops_rev_rotate.c \
			  lis.c lis_utils.c sort_small.c sort_big.c \
			  butterfly.c butterfly_utils.c cost.c cost_target.c \
			  exec_move.c free.c

BONUS_SRC_DIR	= srcs_bonus
BONUS_OBJ_DIR	= objs_bonus
BONUS_SRCS		= checker_bonus.c checker_utils_bonus.c
SHARED_SRCS		= parsing.c stack_init.c stack_utils.c free.c

OBJS		= $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))
BONUS_OBJS	= $(addprefix $(BONUS_OBJ_DIR)/, $(BONUS_SRCS:.c=.o))
SHARED_OBJS	= $(addprefix $(OBJ_DIR)/, $(SHARED_SRCS:.c=.o))

all: $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(IFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(BONUS_OBJ_DIR)/%.o: $(BONUS_SRC_DIR)/%.c | $(BONUS_OBJ_DIR)
	$(CC) $(CFLAGS) $(IFLAGS) -c $< -o $@

$(BONUS_OBJ_DIR):
	mkdir -p $(BONUS_OBJ_DIR)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

bonus: $(LIBFT) $(SHARED_OBJS) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(SHARED_OBJS) $(BONUS_OBJS) $(LIBFT) -o $(BONUS_NAME)

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -rf $(OBJ_DIR) $(BONUS_OBJ_DIR)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all clean fclean re bonus
