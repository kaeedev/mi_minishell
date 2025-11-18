/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 12:12:25 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 12:25:44 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <sys/wait.h>
# include <signal.h>
# include <readline/readline.h>
# include <readline/history.h>
# include "mi_libft/libft.h"

//estados del token
typedef enum e_token_state {
	STATE_DEFAULT,
	STATE_IN_SINGLE_QUOTE,
	STATE_IN_DOUBLE_QUOTE,
	STATE_IN_WORD
}	t_token_state;

//tipos de token
typedef enum e_token_type {
	TOKEN_WORD,
	TOKEN_PIPE,
	TOKEN_REDIRECT_IN,
	TOKEN_REDIRECT_OUT,
	TOKEN_REDIRECT_APPEND,
	TOKEN_HEREDOC
}	t_token_type;

typedef struct s_token {
	char	*content;
	t_token_type type;
	struct s_token *next;
} t_token;

typedef struct s_cmd {
	char	**args;              // Array de argumentos ["ls", "-la", NULL]
	char	*input_file;         // Archivo de input para < redirection
	char	*output_file;        // Archivo de output para > redirection
	int		append_mode;         // 1 si es >>, 0 si es >
	char	*heredoc_delimiter;  // Delimiter para << heredoc
	struct s_cmd *next;          // Siguiente comando en pipeline
} t_cmd;

typedef struct s_expand_context {
	char	**envp;              // Variables de entorno
	int		last_exit_status;    // Exit status del último comando ($?)
} t_expand_context;

typedef struct s_quote_state {
	int		in_single_quote;     // ¿Estamos dentro de 'quotes simples'?
	int		in_double_quote;     // ¿Estamos dentro de "quotes dobles"?
} t_quote_state;

// Function prototypes

// tokens_utils.c
t_token	*find_last_token(t_token *first_token);
void	add_token(t_token **tokens, char *content, t_token_type type);
int		handle_operator_heredoc_pipe_in(char *input, int i, t_token **tokens);
int		handle_operator_append_out(char *input, int i, t_token **tokens);

// word_utils.c
int		is_whitespace(char c);
int		is_operator(char c);
int		skip_whitespace(char *input, int i);
char	*append_char(char *str, char c);
int		should_end_word(char c, t_token_state state);

// word_utils_two.c
int		finalize_word(char *word_content, t_token_state state, t_token **tokens);

// words.c
int		handle_word(char *input, int start_i, t_token **tokens);
int		handle_default_state(char c, char **word_content, t_token_state *state, int i);
int		handle_single_quote_state(char c, char **word_content, t_token_state *state, int i);
int		handle_double_quote_state(char c, char **word_content, t_token_state *state, int i);
int		process_character(char *input, int i, char **word_content, t_token_state *state);

// tokens.c
t_token *tokenize(char *input);
int     handle_operator(char *input, int i, t_token **tokens);
void    free_tokens(t_token *tokens);

// parser_utils.c
t_cmd *create_empty_command(void);
int count_arguments(char **args);
char **copy_arguments(char **old_args, int count);
int add_argument_to_command(t_cmd *cmd, char *arg);
void add_command_to_list(t_cmd **commands, t_cmd *new_cmd);

// parser.c
t_token *process_token(t_cmd **commands, t_cmd **current_cmd, t_token *current_token);
t_cmd *parse_tokens(t_token *tokens);

//redirections.c
t_token *handle_pipe_token(t_cmd **commands, t_cmd **current_cmd);
t_token *handle_redirect_in_token(t_cmd *current_cmd, t_token *current_token);
t_token *handle_redirect_out_token(t_cmd *current_cmd, t_token *current_token);
t_token *handle_redirect_append_token(t_cmd *current_cmd, t_token *current_token);
t_token *handle_heredoc_token(t_cmd *current_cmd, t_token *current_token);

//validate_utils.c
int syntax_error(char *message);
int is_redirection_token(t_token_type type);
void free_command_args(char **args);
void free_command_files(t_cmd *cmd);
void free_single_command(t_cmd *cmd);

//validate.c
int validate_token_sequence(t_token *current);
int validate_syntax(t_token *tokens);
void free_commands(t_cmd *commands);

// Variable expansion functions - Main interface
char	*expand_string(char *str, t_expand_context *ctx);
char	*safe_expand_string(char *str, t_expand_context *ctx);
void	expand_command_args(t_cmd *cmd, t_expand_context *ctx);
void	expand_heredoc_delimiter(t_cmd *cmd, t_expand_context *ctx);
t_expand_context	*init_expand_context(char **envp, int exit_status);
void	free_expand_context(t_expand_context *ctx);

// Variable extraction and processing
char	*extract_var_name(char *str, int start_pos, int *end_pos);
char	*get_var_value(char *var_name, t_expand_context *ctx);
char	*expand_with_quotes(char *str, t_expand_context *ctx);

// Quote state management
t_quote_state	*init_quote_state(void);
void	update_quote_state(char c, t_quote_state *state);
int		should_expand_at_position(t_quote_state *state);

// String manipulation utilities
char	*append_char_to_result(char *result, char c, int *result_len);
char	*append_string_to_result(char *result, char *str, int *result_len);
char	*process_variable_expansion(char *str, int start_pos, char **result,
		int *result_len, int *current_pos, t_expand_context *ctx);
char	*process_single_char(char *str, int *i, char **result, int *result_len,
		t_quote_state *state, t_expand_context *ctx);

// Variable validation utilities
int		is_valid_var_char(char c);
int		is_special_var(char c);
int		needs_expansion(char *str);

// Environment variable handling
char	*find_env_var(char *var_name, char **envp);
char	*get_special_var_value(char *var_name, t_expand_context *ctx);

// Parser integration functions
t_cmd	*parse_and_expand(t_token *tokens, char **envp, int last_exit_status);

// Testing functions
int		run_development_tests(void);
int		run_expansion_tests(void);
t_expand_context	*create_test_context(void);

#endif