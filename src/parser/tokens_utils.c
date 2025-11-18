/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 12:26:26 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/09 13:29:20 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_token	*find_last_token(t_token *first_token)
{
	t_token *current;

	current = first_token;
	while (current->next != NULL)
		current = current->next;
	return (current);
}

void	add_token(t_token **tokens, char *content, t_token_type type)
{
	t_token *new_token;
	t_token	*last_token;

	new_token = malloc(sizeof(t_token));
	if (!new_token)
		return ;
	new_token->content = ft_strdup(content);
	new_token->type = type;
	new_token->next = NULL;
	if (*tokens == NULL)
		*tokens = new_token;
	else
	{
		last_token = find_last_token(*tokens);
		last_token->next = new_token;
	}
}

int	handle_operator_heredoc_pipe_in(char *input, int i, t_token **tokens)
{
	char str;

	str = input[i];
	if (str == '<')
	{
		if (input[i + 1] == '<')
		{
			add_token(tokens, "<<", TOKEN_HEREDOC);
			return (i + 2);
		}
		else
		{
			add_token(tokens, "<", TOKEN_REDIRECT_IN);
			return (i + 1);
		}
	}
	if (str == '|')
	{
		add_token(tokens, "|", TOKEN_PIPE);
		return (i + 1);
	}
	return (i);
}

int	handle_operator_append_out(char *input, int i, t_token **tokens)
{
	char	str;

	str = input[i];
	if (str == '>')
	{
		if (input[i + 1] == '>')
		{
			add_token(tokens, ">>", TOKEN_REDIRECT_APPEND);
			return (i + 2);
		}
		else
		{
			add_token(tokens, ">", TOKEN_REDIRECT_OUT);
			return (i + 1);
		}
	}
	return (i);
}