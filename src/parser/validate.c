/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 11:13:46 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 11:21:48 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int validate_token_sequence(t_token *current)
{
	if (current->type == TOKEN_PIPE)
	{
		if (!current->next)
			return (syntax_error("syntax error near unexpected token `newline'"));
		if (current->next->type == TOKEN_PIPE)
			return (syntax_error("syntax error near unexpected token `|'"));
	}
	else if (is_redirection_token(current->type))
	{
		if (!current->next || current->next->type != TOKEN_WORD)
			return (syntax_error("syntax error near unexpected token `newline'"));
	}
	return (1);
}

int validate_syntax(t_token *tokens)
{
	t_token *current;
	t_token *prev;

	if (!tokens)
		return (0);
	current = tokens;
	prev = NULL;
	if (current->type == TOKEN_PIPE)
		return (syntax_error("syntax error near unexpected token `|'"));
	while (current)
	{
		if (!validate_token_sequence(current))
			return (0);
		prev = current;
		current = current->next;
	}
	if (prev && is_redirection_token(prev->type))
		return (syntax_error("syntax error near unexpected token `newline'"));
	return (1);
}

void free_commands(t_cmd *commands)
{
	t_cmd *current;
	t_cmd *next;

	current = commands;
	while (current)
	{
		next = current->next;
		free_single_command(current);
		current = next;
	}
}
