/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 12:22:18 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/17 19:47:55 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_token *tokenize(char *input)
{
	t_token *tokens;
	int i;

	if (!input || !*input)
		return (NULL);
	tokens = NULL;
	i = 0;
	while (i < ft_strlen(input))
	{
		if (is_whitespace(input[i]))
			i = skip_whitespace(input, i);
		else if (is_operator(input[i]))
		{
			i = handle_operator(input, i, &tokens);
			if (i == -1)
				return (free_tokens(tokens), NULL);
		}
		else
		{
			i = handle_word(input, i, &tokens);
			if (i == -1)
				return (free_tokens(tokens), NULL);
		}
	}
	return (tokens);
}

int handle_operator(char *input, int i, t_token **tokens)
{
	char c;

	c = input[i];

	if (c == '<' || c == '|')
		return (handle_operator_heredoc_pipe_in(input, i, tokens));
	else if (c == '>')
		return (handle_operator_append_out(input, i, tokens));

	return (i + 1);
}

void free_tokens(t_token *tokens)
{
	t_token *current;
	t_token *next;

	current = tokens;
	while (current)
	{
		next = current->next;
		free(current->content);
		free(current);
		current = next;
	}
}