/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_utils_two.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 11:41:46 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 12:08:40 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Procesa la expansión de una variable específica */
char	*process_variable_expansion(char *str, int start_pos, char **result,
		int *result_len, int *current_pos, t_expand_context *ctx)
{
	char	*var_name;
	char	*var_value;
	int		end_pos;
	
	var_name = extract_var_name(str, start_pos, &end_pos);
	if (!var_name)
	{
		// Si no es variable válida, copiar el $ como literal
		*result = append_char_to_result(*result, '$', result_len);
		(*current_pos)++;
		return (*result);
	}
	
	var_value = get_var_value(var_name, ctx);
	*result = append_string_to_result(*result, var_value, result_len);
	
	free(var_name);
	free(var_value);
	
	*current_pos = end_pos + 1; // Posición después de la variable
	return (*result);
}

/* Procesa un carácter individual durante la expansión */
char	*process_single_char(char *str, int *i, char **result, int *result_len,
		t_quote_state *state, t_expand_context *ctx)
{
	update_quote_state(str[*i], state);
	
	if (str[*i] == '$' && should_expand_at_position(state))
	{
		*result = process_variable_expansion(str, *i, result, 
											result_len, i, ctx);
	}
	else
	{
		*result = append_char_to_result(*result, str[*i], result_len);
		(*i)++;
	}
	
	return (*result);
}

/* Procesa un carácter individual durante la expansión */
char	*process_single_char(char *str, int *i, char **result, int *result_len,
		t_quote_state *state, t_expand_context *ctx)
{
	update_quote_state(str[*i], state);
	
	if (str[*i] == '$' && should_expand_at_position(state))
	{
		*result = process_variable_expansion(str, *i, result, 
											result_len, i, ctx);
	}
	else
	{
		*result = append_char_to_result(*result, str[*i], result_len);
		(*i)++;
	}
	
	return (*result);
}

/* Procesa la expansión de una variable específica */
char	*process_variable_expansion(char *str, int start_pos, char **result,
		int *result_len, int *current_pos, t_expand_context *ctx)
{
	char	*var_name;
	char	*var_value;
	int		end_pos;
	
	var_name = extract_var_name(str, start_pos, &end_pos);
	if (!var_name)
	{
		// Si no es variable válida, copiar el $ como literal
		*result = append_char_to_result(*result, '$', result_len);
		(*current_pos)++;
		return (*result);
	}
	
	var_value = get_var_value(var_name, ctx);
	*result = append_string_to_result(*result, var_value, result_len);
	
	free(var_name);
	free(var_value);
	
	*current_pos = end_pos + 1; // Posición después de la variable
	return (*result);
}