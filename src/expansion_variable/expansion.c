/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 11:32:26 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 12:19:17 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Inicializa el contexto de expansión */
t_expand_context	*init_expand_context(char **envp, int exit_status)
{
	t_expand_context	*ctx;
	
	ctx = malloc(sizeof(t_expand_context));
	if (!ctx)
		return (NULL);
		
	ctx->envp = envp;
	ctx->last_exit_status = exit_status;
	
	return (ctx);
}

/* Libera el contexto de expansión */
void	free_expand_context(t_expand_context *ctx)
{
	if (ctx)
		free(ctx);
}


/* Verifica si debemos expandir en la posición actual */
int	should_expand_at_position(t_quote_state *state)
{
	// NO expandir dentro de comillas simples
	if (state->in_single_quote)
		return (0);
		
	// SÍ expandir en comillas dobles y sin comillas
	return (1);
}

/* Inicializa los recursos para la expansión */
char	*init_expansion_resources(t_quote_state **state)
{
	char	*result;
	
	*state = init_quote_state();
	if (!*state)
		return (NULL);
		
	result = ft_strdup("");
	return (result);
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

/* Expande string respetando las reglas de comillas */
char	*expand_with_quotes(char *str, t_expand_context *ctx)
{
	t_quote_state	*state;
	char			*result;
	int				result_len;
	int				i;
	
	if (!str || !ctx)
		return (ft_strdup(""));
		
	result = init_expansion_resources(&state);
	if (!result)
		return (NULL);
		
	result_len = 0;
	i = 0;
	while (str[i])
	{
		result = process_single_char(str, &i, &result, &result_len, state, ctx);
		if (!result)
			break;
	}
	
	free(state);
	return (result);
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

/* Copia un string al resultado */
char	*append_string_to_result(char *result, char *str, int *result_len)
{
	char	*new_result;
	int		str_len;
	int		i;
	int		j;
	
	if (!str)
		return (result);
		
	str_len = ft_strlen(str);
	new_result = malloc(*result_len + str_len + 1);
	if (!new_result)
		return (NULL);
		
	i = 0;
	while (i < *result_len)
	{
		new_result[i] = result[i];
		i++;
	}
	
	j = 0;
	while (j < str_len)
	{
		new_result[i + j] = str[j];
		j++;
	}
	new_result[i + j] = '\0';
	
	if (result)
		free(result);
	*result_len += str_len;
	
	return (new_result);
}


