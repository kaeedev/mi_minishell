/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   word_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 18:44:04 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/17 19:36:37 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int is_whitespace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

int is_operator(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

int skip_whitespace(char *input, int i)
{
	while (input[i] && is_whitespace(input[i]))
		i++;
	return (i);
}

char	*append_char(char *str, char c)
{
	char	temp_str[2];
	char	*result;

	temp_str[0] = c;
	temp_str[1] = '\0';
	result = ft_strjoin(str, temp_str);
	free(str);
	return(result);
}

int should_end_word(char c, t_token_state state)
{
	if (state != STATE_DEFAULT)
		return (0);
	if (is_whitespace(c) || is_operator(c))
		return (1);
	return (0);
}