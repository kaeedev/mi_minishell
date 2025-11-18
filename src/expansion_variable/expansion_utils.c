/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/01 00:00:00 by student           #+#    #+#             */
/*   Updated: 2025/10/31 12:30:50 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Verifica si un caracter es válido para nombres de variables */
int	is_valid_var_char(char c)
{
	return (ft_isalnum(c) || c == '_');
}

/* Verifica si es una variable especial ($? o $$) */
int	is_special_var(char c)
{
	return (c == '?' || c == '$');
}

/* Calcula la longitud del nombre de variable */
int	get_var_name_length(char *str, int start_pos)
{
	int	len;
	
	if (is_special_var(str[start_pos]))
		return (1);
	
	len = 0;
	while (str[start_pos + len] && is_valid_var_char(str[start_pos + len]))
		len++;
		
	return (len);
}

/* Extrae el nombre de variable desde la posición dada */
char	*extract_var_name(char *str, int start_pos, int *end_pos)
{
	int		len;
	char	*var_name;
	int		i;
	
	if (!str || str[start_pos] != '$')
		return (NULL);
	start_pos++; // Saltar el $
	len = get_var_name_length(str, start_pos);
	if (len == 0) // $ solo, sin variable válida
	{
		*end_pos = start_pos - 1; // Volver al $
		return (NULL); // Indicar que no hay variable válida
	}
	var_name = malloc(len + 1);
	if (!var_name)
		return (NULL);
	i = 0;
	while (i < len)
	{
		var_name[i] = str[start_pos + i];
		i++;
	}
	var_name[i] = '\0';
	*end_pos = start_pos + len - 1; // Última posición del nombre
	return (var_name);
}

