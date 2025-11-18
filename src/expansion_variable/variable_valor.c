/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   variable_valor.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 11:31:30 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 11:32:17 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Busca una variable en el array de entorno */
char	*find_env_var(char *var_name, char **envp)
{
	int		i;
	int		name_len;
	char	*env_value;
	
	if (!var_name || !envp)
		return (NULL);
		
	name_len = ft_strlen(var_name);
	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], var_name, name_len) == 0 
			&& envp[i][name_len] == '=')
		{
			env_value = envp[i] + name_len + 1; // Saltar "VAR="
			return (ft_strdup(env_value));
		}
		i++;
	}
	return (ft_strdup("")); // Variable no encontrada = string vacío
}

/* Obtiene el valor de variables especiales */
char	*get_special_var_value(char *var_name, t_expand_context *ctx)
{
	if (ft_strcmp(var_name, "?") == 0)
		return (ft_itoa(ctx->last_exit_status));
	if (ft_strcmp(var_name, "$") == 0)
		return (ft_itoa(getpid())); // Process ID
		
	return (ft_strdup("")); // Variable especial no reconocida
}

/* Obtiene el valor de cualquier variable */
char	*get_var_value(char *var_name, t_expand_context *ctx)
{
	if (!var_name || !ctx)
		return (ft_strdup(""));
		
	// Variables especiales
	if (is_special_var(var_name[0]) && ft_strlen(var_name) == 1)
		return (get_special_var_value(var_name, ctx));
		
	// Variables de entorno
	return (find_env_var(var_name, ctx->envp));
}