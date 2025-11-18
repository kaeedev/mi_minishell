/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   words.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 19:23:09 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 12:36:06 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int handle_word(char *input, int start_i, t_token **tokens)
{
	int i;
	char *word_content;
	t_token_state state;

	i = start_i;
	word_content = ft_strdup("");
	state = STATE_DEFAULT;
	while (i < ft_strlen(input))
	{
		i = process_character(input, i, &word_content, &state);
		if (i == -1)
		{
			free(word_content);
			return (-1);
		}
		if (should_end_word(input[i], state))
			break;
	}
	if (finalize_word(word_content, state, tokens) == -1)
		return (-1);
	return (i);
}

int handle_default_state(char c, char **word_content, t_token_state *state, int i)
{
	if (c == '\'')
	{
		*state = STATE_IN_SINGLE_QUOTE;
		// No añadir la comilla de apertura
	}
	else if (c == '"')
	{
		*state = STATE_IN_DOUBLE_QUOTE;
		// No añadir la comilla de apertura
	}
	else if (is_whitespace(c) || is_operator(c))
	{
		return (i); // No incrementar, terminar palabra
	}
	else
	{
		*word_content = append_char(*word_content, c);
	}

	return (i + 1);
}

int handle_single_quote_state(char c, char **word_content, t_token_state *state, int i)
{
	if (c == '\'')
	{
		*state = STATE_DEFAULT;
		// No añadir la comilla de cierre
	}
	else
	{
		// Añadir solo el contenido entre comillas
		*word_content = append_char(*word_content, c);
	}

	return (i + 1);
}

int handle_double_quote_state(char c, char **word_content, t_token_state *state, int i)
{
	if (c == '"')
	{
		*state = STATE_DEFAULT;
		// No añadir la comilla de cierre
	}
	else
	{
		// Añadir solo el contenido entre comillas
		*word_content = append_char(*word_content, c);
	}

	return (i + 1);
}

int process_character(char *input, int i, char **word_content, t_token_state *state)
{
	char current_char;

	current_char = input[i];

	if (*state == STATE_DEFAULT)
		return (handle_default_state(current_char, word_content, state, i));
	else if (*state == STATE_IN_SINGLE_QUOTE)
		return (handle_single_quote_state(current_char, word_content, state, i));
	else if (*state == STATE_IN_DOUBLE_QUOTE)
		return (handle_double_quote_state(current_char, word_content, state, i));

	return (i + 1);
}