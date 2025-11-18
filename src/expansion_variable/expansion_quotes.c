/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_quotes.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 11:37:33 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 11:40:03 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Inicializa el estado de comillas */
t_quote_state	*init_quote_state(void)
{
	t_quote_state	*state;
	
	state = malloc(sizeof(t_quote_state));
	if (!state)
		return (NULL);
		
	state->in_single_quote = 0;
	state->in_double_quote = 0;
	
	return (state);
}

/* Actualiza el estado de comillas según el carácter actual */
void	update_quote_state(char c, t_quote_state *state)
{
	if (c == '\'' && !state->in_double_quote)
		state->in_single_quote = !state->in_single_quote;
	else if (c == '"' && !state->in_single_quote)
		state->in_double_quote = !state->in_double_quote;
}

/* Copia un carácter al resultado */
char	*append_char_to_result(char *result, char c, int *result_len)
{
	char	*new_result;
	int		i;
	
	new_result = malloc(*result_len + 2); // +1 para el char, +1 para \0
	if (!new_result)
		return (NULL);
		
	i = 0;
	while (i < *result_len)
	{
		new_result[i] = result[i];
		i++;
	}
	new_result[i] = c;
	new_result[i + 1] = '\0';
	
	if (result)
		free(result);
	(*result_len)++;
	
	return (new_result);
}

/* Copia el contenido existente al nuevo resultado */
char	*copy_existing_content(char *result, char *new_result, int result_len)
{
	int	i;
	
	i = 0;
	while (i < result_len)
	{
		new_result[i] = result[i];
		i++;
	}
	return (new_result);
}

/* Copia el string nuevo al resultado */
char	*copy_new_string(char *new_result, char *str, int start_pos)
{
	int	j;
	
	j = 0;
	while (str[j])
	{
		new_result[start_pos + j] = str[j];
		j++;
	}
	new_result[start_pos + j] = '\0';
	return (new_result);
}
