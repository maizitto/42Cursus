NAME = cub3d
CC = gcc
CFLAGS = -Wall -Wextra -Werror -O3
INCLUDES = -I/usr/include -Imlx -Isrc

# System-specific variables
UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Linux)
    LDFLAGS = -Lmlx -lmlx -L/usr/lib -lXext -lX11 -lm -lz
    MLX_VERSION_DIR = mlx-versions/mlx-linux
    MLX_LIB = libmlx.a
else ifeq ($(UNAME_S),Darwin)
    LDFLAGS = -Lmlx -lmlx -framework OpenGL -framework AppKit -Wl,-rpath,@loader_path/mlx
    MLX_VERSION_DIR = mlx-versions/mlx-mac
    MLX_LIB = libmlx.dylib
endif

MLX_DIR = mlx/
MLX_PATH = $(MLX_DIR)$(MLX_LIB)

.PHONY: all clean fclean re mlx ascii_art

all: $(NAME) ascii_art

mlx: $(MLX_PATH)

$(MLX_PATH):
	@if [ ! -d "$(MLX_DIR)" ]; then \
		mkdir -p $(MLX_DIR); \
		cp -r $(MLX_VERSION_DIR)/* $(MLX_DIR); \
	fi
	@if [ "$(UNAME_S)" = "Linux" ]; then \
		cd $(MLX_DIR) && ./configure; \
	fi
	$(MAKE) -C $(MLX_DIR)

ascii_art:
	@echo "\033[1;34m ██████╗██╗   ██╗██████╗ ██████╗ ██████╗ \033[0m"
	@echo "\033[1;35m██╔════╝██║   ██║██╔══██╗╚════██╗██╔══██╗\033[0m"
	@echo "\033[1;36m██║     ██║   ██║██████╔╝ █████╔╝██║  ██║\033[0m"
	@echo "\033[1;34m██║     ██║   ██║██╔══██╗ ╚═══██╗██║  ██║\033[0m"
	@echo "\033[1;35m╚██████╗╚██████╔╝██████╔╝██████╔╝██████╔╝\033[0m"
	@echo "\033[1;36m ╚═════╝ ╚═════╝ ╚═════╝ ╚═════╝ ╚═════╝ \033[0m"

SRCS = cub3d.c \
		src/exit/errors.c src/exit/clear.c \
		src/utils/split.c src/utils/utils.c src/utils/fps.c src/utils/game_utils.c\
		src/gnl/get_next_line.c src/gnl/get_next_line_utils.c \
		src/init/init_struct.c src/init/init_struct2.c src/init/init_game.c src/init/init_engine.c \
		src/validator/file_function.c src/validator/flood.c src/validator/parser.c src/validator/validate_map.c \
		src/movement/input.c src/movement/moves.c src/movement/rotate.c \
		src/visual/game.c src/visual/raycasting.c src/visual/texture.c \
		src/minimap/minimap.c src/minimap/minimap_aux.c \

OBJS = $(SRCS:%.c=obj/%.o)

HEADERS = $(wildcard includes/*.h)

$(NAME): $(OBJS) $(MLX_PATH)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $(NAME)

obj/%.o: %.c $(HEADERS) | $(MLX_PATH)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@rm -rf obj
	@if [ -d "$(MLX_DIR)" ]; then $(MAKE) -C $(MLX_DIR) clean; fi

norminette:
	norminette src/
	norminette includes/


fclean: clean
	@rm -f $(NAME)
	@rm -rf $(MLX_DIR)
re: fclean all
