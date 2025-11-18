/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_utils_three.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 12:10:23 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 12:10:35 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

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