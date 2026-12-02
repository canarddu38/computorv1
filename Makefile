NAME			= computor
SRCS_DIR		= srcs
OBJ_DIR			= obj
C_FILES			= $(shell find $(SRCS_DIR) -type f -name "*.c")
O_FILES			= $(C_FILES:$(SRCS_DIR)/%.c=$(OBJ_DIR)/%.o)
C_FLAGS			= -Wall -Wextra -Werror -Iinclude

# bonus math symbols
# C_FLAGS			+= -DUSE_UNICODE

all: $(NAME)

bonus: C_FLAGS += -DUSE_BONUS -DUSE_UNICODE
bonus: re

$(NAME): $(O_FILES)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(C_FLAGS) $^ -o $@

$(OBJ_DIR)/%.o: $(SRCS_DIR)/%.c
	@mkdir -p "$(shell dirname "$@")"
	$(CC) $(C_FLAGS) -c $^ -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re bonus
