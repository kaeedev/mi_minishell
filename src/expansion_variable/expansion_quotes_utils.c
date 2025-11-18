/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_quotes_utils.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 11:40:19 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 12:07:59 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Copia un string al resultado */
char	*append_string_to_result(char *result, char *str, int *result_len)
{
	char	*new_result;
	int		str_len;
	
	if (!str)
		return (result);
		
	str_len = ft_strlen(str);
	new_result = malloc(*result_len + str_len + 1);
	if (!new_result)
		return (NULL);
		
	new_result = copy_existing_content(result, new_result, *result_len);
	new_result = copy_new_string(new_result, str, *result_len);
	
	if (result)
		free(result);
	*result_len += str_len;
	
	return (new_result);
}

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
