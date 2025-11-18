/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 11:26:47 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 12:11:42 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_token *process_token(t_cmd **commands, t_cmd **current_cmd, t_token *current_token)
{
	if (current_token->type == TOKEN_WORD)
	{
		add_argument_to_command(*current_cmd, current_token->content);
	}
	else if (current_token->type == TOKEN_PIPE)
	{
		handle_pipe_token(commands, current_cmd);
	}
	else if (current_token->type == TOKEN_REDIRECT_IN)
	{
		current_token = handle_redirect_in_token(*current_cmd, current_token);
	}
	else if (current_token->type == TOKEN_REDIRECT_OUT)
	{
		current_token = handle_redirect_out_token(*current_cmd, current_token);
	}
	else if (current_token->type == TOKEN_REDIRECT_APPEND)
	{
		current_token = handle_redirect_append_token(*current_cmd, current_token);
	}
	else if (current_token->type == TOKEN_HEREDOC)
	{
		current_token = handle_heredoc_token(*current_cmd, current_token);
	}
	return (current_token);
}

t_cmd *parse_tokens(t_token *tokens)
{
	t_cmd *commands;
	t_cmd *current_cmd;
	t_token *current_token;

	if (!tokens)
		return (NULL);
	if (!validate_syntax(tokens))
		return (NULL);
	commands = NULL;
	current_cmd = create_empty_command();
	current_token = tokens;
	while (current_token)
	{
		current_token = process_token(&commands, &current_cmd, current_token);
		if (!current_token)
		{
			free_commands(commands);
			free_commands(current_cmd);
			return (NULL);
		}
		current_token = current_token->next;
	}
	add_command_to_list(&commands, current_cmd);
	return (commands);
}

/* Función que integra parsing + expansión */
t_cmd	*parse_and_expand(t_token *tokens, char **envp, int last_exit_status)
{
	t_cmd				*commands;
	t_cmd				*current;
	t_expand_context	*ctx;
	
	// 1. Parsing normal (sin expansión)
	commands = parse_tokens(tokens);
	if (!commands)
		return (NULL);
	// 2. Crear contexto de expansión
	ctx = init_expand_context(envp, last_exit_status);
	if (!ctx)
	{
		free_commands(commands);
		return (NULL);
	}
	// 3. Expandir cada comando
	current = commands;
	while (current)
	{
		expand_command_args(current, ctx);
		current = current->next;
	}
	// 4. Limpiar contexto
	free_expand_context(ctx);
	return (commands);
}
