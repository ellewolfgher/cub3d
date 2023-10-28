SRC =	ft_errors.c \
		ft_gnl_utils.c \
		ft_gnl.c \
		ft_init_2.c \
		ft_init.c \
		ft_keys.c \
		ft_validate_map.c \
		ft_validate_map_assertions.c \
		ft_parsing_map.c \
		ft_parsing.c \
		ft_raycast_more.c \
		ft_raycast.c \
		ft_raycast_moves.c \
		ft_sprites.c \
		ft_utils_2.c \
		ft_utils_3.c \
		ft_utils_4.c \
		ft_utils_save.c \
		ft_utils.c \
		ft_split.c \
		ft_atoi.c \
		ft_strtrim.c \
		main.c

NAME = cub3D

MLX_DIR = mlx
MLX = mlx/libmlx.a
CC = gcc

CFLAGS = -Wall -Wextra -Werror -g #-fsanitize=address

OBJ_DIR = obj
SRC_DIR = src
INC_DIR = inc

OBJ = $(addprefix $(OBJ_DIR)/,$(SRC:.c=.o))
DPD = $(addprefix $(OBJ_DIR)/,$(SRC:.c=.d))

.c.o:
	${CC} ${CFLAGS} -c$< -o ${<:.c=.o}

all: $(MLX)
	@$(MAKE) -j $(NAME)
$(NAME): $(OBJ) 
		${CC} $(CFLAGS) -o $(NAME) $(OBJ) -L $(MLX_DIR) -lmlx -lm -lbsd -lX11 -lXext
		@echo $(NAME) : Created !

$(MLX):
	make -C $(MLX_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | .gitignore
		@mkdir -p $(OBJ_DIR)
		${CC} $(CFLAGS) -I $(INC_DIR) -I $(MLX_DIR) -c $< -o $@

valgrind: all
	valgrind --leak-check=full --show-leak-kinds=all ./$(NAME) maps/map-pdf.cub

.gitignore:
		@echo $(NAME) > .gitignore

clean:
	@rm -rf $(OBJ_DIR)
	@make clean -C $(MLX_DIR)
	@echo "obj deleted"

fclean:	clean
	@rm -rf $(NAME)
	@echo "[$(NAME)]: deleted"

re: fclean all

.PHONY: all, clean, fclean, re, valgrind

-include $(DPD)
