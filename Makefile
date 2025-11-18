# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/11 13:39:10 by luviso-p          #+#    #+#              #
#    Updated: 2025/10/31 12:23:36 by luviso-p         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
CC = cc
CFLAGS = -Wextra -Wall -Werror -g
LDFLAGS = -lreadline

# Directories
SRCDIR = src
OBJDIR = obj
LIBFTDIR = includes/mi_libft

# Source files
SOURCES = main.c \
          test.c \
          parser/tokens.c \
          parser/tokens_utils.c \
          parser/words.c \
          parser/word_utils.c \
          parser/word_utils_two.c \
          parser/parser.c \
          parser/parser_utils.c \
          parser/redirections.c \
          parser/validate.c \
          parser/validate_utils.c \
          expansion_variable/expansion_main.c \
          expansion_variable/expansion_cmd_utils.c \
          expansion_variable/expansion_utils.c \
          expansion_variable/expansion.c \
          expansion_variable/expansion_cmd.c \
          expansion_variable/expansion_quotes.c \
          expansion_variable/variable_valor.c

OBJECTS = $(SOURCES:%.c=$(OBJDIR)/%.o)

# Colors
GREEN = \033[0;32m
BLUE = \033[0;34m
NC = \033[0m

all: $(NAME)

# Build libft first, then minishell
$(NAME): $(OBJDIR) $(OBJECTS) libft
	@echo "$(BLUE)Creating executable $@...$(NC)"
	@$(CC) $(OBJECTS) -L$(LIBFTDIR) -lft $(LDFLAGS) -o $(NAME)
	@echo "$(GREEN)✅ $(NAME) compiled successfully!$(NC)"

# Create object directory
$(OBJDIR):
	@mkdir -p $(OBJDIR)
	@mkdir -p $(OBJDIR)/parser
	@mkdir -p $(OBJDIR)/expansion_variable

# Compile source files
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -Iincludes -I$(LIBFTDIR) -c $< -o $@
	@printf "Compiling: $(notdir $<)\r"

# Build libft
libft:
	@$(MAKE) -C $(LIBFTDIR)

clean:
	@rm -rf $(OBJDIR)
	@find $(SRCDIR) -name "*.o" -delete
	@$(MAKE) -C $(LIBFTDIR) clean
	@echo "$(GREEN)Clean objects files.$(NC)"

fclean: clean
	@rm -rf $(NAME)
	@$(MAKE) -C $(LIBFTDIR) fclean
	@echo "Clean all."

re: fclean all

.PHONY: all clean fclean re libft