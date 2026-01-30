#******************************************************************************#
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: marferri <marferri@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/26 11:42:47 by marferri          #+#    #+#              #
#    Updated: 2026/01/26 12:59:04 by marferri         ###   ########.fr        #
#                                                                              #
#******************************************************************************#

# ============================================================================ #
#                                 VARIABLES                                    #
# ============================================================================ #

NAME		:= philo
CC			:= cc
CFLAGS		:= -Wall -Wextra -Werror -pthread -g3
DEBUG_FLAGS	:= -fsanitize=thread
INCLUDES	:= -I./includes

# ============================================================================ #
#                                DIRECTORIES                                   #
# ============================================================================ #

SRC_DIR		:= src
OBJ_DIR		:= obj
INC_DIR		:= includes
TEST_DIR	:= tests

# ============================================================================ #
#                                SOURCE FILES                                  #
# ============================================================================ #

SRCS		:= $(SRC_DIR)/main.c \
			   $(SRC_DIR)/init.c \
			   $(SRC_DIR)/philosopher.c \
			   $(SRC_DIR)/routine.c \
			   $(SRC_DIR)/monitor.c \
			   $(SRC_DIR)/actions.c \
			   $(SRC_DIR)/utils.c \
		   $(SRC_DIR)/getters.c $(SRC_DIR)/utils_getters.c \
			   $(SRC_DIR)/cleanup.c \
			   $(SRC_DIR)/time.c \
			   $(SRC_DIR)/validation.c

OBJS		:= $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS		:= $(OBJS:.o=.d)

# ============================================================================ #
#                                  COLORS                                      #
# ============================================================================ #

RED			:= \033[31m
GREEN		:= \033[32m
YELLOW		:= \033[33m
BLUE		:= \033[34m
MAGENTA		:= \033[35m
CYAN		:= \033[36m
WHITE		:= \033[37m
RESET		:= \033[0m

# ============================================================================ #
#                                   RULES                                      #
# ============================================================================ #

.PHONY: all clean fclean re debug test help

all: $(NAME)

$(NAME): $(OBJS)
	@printf "$(BLUE)[LINK]$(RESET) Linking executable: $(GREEN)$(NAME)$(RESET)\n"
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@printf "$(GREEN)✓ $(NAME) compiled successfully!$(RESET)\n"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@printf "$(YELLOW)[CC]$(RESET) Compiling: $(notdir $<)\n"
	@$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# ============================================================================ #
#                                DEBUG RULES                                   #
# ============================================================================ #

debug: CFLAGS += $(DEBUG_FLAGS)
debug: clean $(NAME)
	@printf "$(MAGENTA)🐛 Debug version compiled with sanitizers$(RESET)\n"

valgrind: $(NAME)
	@printf "$(CYAN)🔍 Running valgrind...$(RESET)\n"
	@valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(NAME) 5 800 200 200

helgrind: $(NAME)
	@printf "$(CYAN)🧵 Running helgrind (thread checker)...$(RESET)\n"
	@valgrind --tool=helgrind ./$(NAME) 5 800 200 200

# ============================================================================ #
#                                 TEST RULES                                   #
# ============================================================================ #

test: $(NAME)
	@printf "$(CYAN)🧪 Running basic tests...$(RESET)\n"
	@printf "$(YELLOW)Test 1:$(RESET) 1 philosopher (should die)\n"
	@timeout 10 ./$(NAME) 1 800 200 200 || true
	@printf "\n$(YELLOW)Test 2:$(RESET) 5 philosophers\n"
	@timeout 10 ./$(NAME) 5 800 200 200 5 || true
	@printf "\n$(YELLOW)Test 3:$(RESET) 4 philosophers (no one should die)\n"
	@timeout 10 ./$(NAME) 4 410 200 200 || true

test-death: $(NAME)
	@printf "$(CYAN)💀 Testing death scenarios...$(RESET)\n"
	@./$(NAME) 1 800 200 200

test-no-death: $(NAME)
	@printf "$(CYAN)🍽️  Testing no-death scenarios...$(RESET)\n"
	@timeout 15 ./$(NAME) 5 800 200 200 7 || true

benchmark: $(NAME)
	@printf "$(CYAN)⚡ Running performance benchmarks...$(RESET)\n"
	@time ./$(NAME) 200 800 200 200 7

# ============================================================================ #
#                                CLEAN RULES                                   #
# ============================================================================ #

clean:
	@printf "$(RED)[CLEAN]$(RESET) Removing object files...\n"
	@rm -rf $(OBJ_DIR)
	@printf "$(GREEN)✓ Object files cleaned$(RESET)\n"

fclean: clean
	@printf "$(RED)[FCLEAN]$(RESET) Removing executable...\n"
	@rm -f $(NAME)
	@printf "$(GREEN)✓ All files cleaned$(RESET)\n"

re: fclean all

# ============================================================================ #
#                               UTILITY RULES                                  #
# ============================================================================ #

norm:
	@printf "$(BLUE)📋 Running norminette...$(RESET)\n"
	@norminette $(SRC_DIR) $(INC_DIR) | grep -v "OK!" || true

install-deps:
	@printf "$(BLUE)📦 Installing dependencies...$(RESET)\n"
	@sudo apt update
	@sudo apt install -y valgrind build-essential

help:
	@printf "$(CYAN)🚀 Philosophers Project - Available Commands:$(RESET)\n\n"
	@printf "$(GREEN)Building:$(RESET)\n"
	@printf "  make          - Build the project\n"
	@printf "  make debug    - Build with debug flags and sanitizers\n"
	@printf "  make re       - Clean and rebuild\n\n"
	@printf "$(GREEN)Testing:$(RESET)\n"
	@printf "  make test     - Run basic test suite\n"
	@printf "  make test-death    - Test death scenarios\n"
	@printf "  make test-no-death - Test survival scenarios\n"
	@printf "  make benchmark     - Run performance benchmarks\n"
	@printf "  make valgrind      - Run with valgrind leak checker\n"
	@printf "  make helgrind      - Run with helgrind thread checker\n\n"
	@printf "$(GREEN)Maintenance:$(RESET)\n"
	@printf "  make clean    - Remove object files\n"
	@printf "  make fclean   - Remove all generated files\n"
	@printf "  make norm     - Run norminette checker\n"
	@printf "  make install-deps - Install system dependencies\n\n"
	@printf "$(GREEN)Example usage:$(RESET)\n"
	@printf "  ./$(NAME) [num_philos] [time_to_die] [time_to_eat] [time_to_sleep] [meals_count]\n"
	@printf "  ./$(NAME) 5 800 200 200 7\n\n"

# Include dependency files
-include $(DEPS)

