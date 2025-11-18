/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_main.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 11:43:25 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 11:50:09 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Valida los parámetros de entrada para expansión */
int	validate_expansion_params(char *str, t_expand_context *ctx)
{
	if (!str)
		return (0);
	if (!ctx)
		return (0);
	if (!ctx->envp)
		return (0);
		
	return (1);
}

/* Función principal de expansión de variables */
char	*expand_string(char *str, t_expand_context *ctx)
{
	char	*expanded_result;
	
	// Validar parámetros
	if (!validate_expansion_params(str, ctx))
		return (ft_strdup(""));
		
	// Si el string está vacío, retornar string vacío
	if (ft_strlen(str) == 0)
		return (ft_strdup(""));
		
	// Si no contiene $, no hay nada que expandir
	if (!ft_strchr(str, '$'))
		return (ft_strdup(str));
		
	// Realizar expansión con manejo de comillas
	expanded_result = expand_with_quotes(str, ctx);
	
	// Si falló la expansión, retornar string original
	if (!expanded_result)
		return (ft_strdup(str));
		
	return (expanded_result);
}

/* Verifica si un string necesita expansión */
int	needs_expansion(char *str)
{
	int	i;
	int	in_single_quote;
	
	if (!str || !ft_strchr(str, '$'))
		return (0);
		
	i = 0;
	in_single_quote = 0;
	
	while (str[i])
	{
		if (str[i] == '\'' && !in_single_quote)
			in_single_quote = 1;
		else if (str[i] == '\'' && in_single_quote)
			in_single_quote = 0;
		else if (str[i] == '$' && !in_single_quote)
			return (1); // Encontramos $ fuera de comillas simples
		i++;
	}
	
	return (0); // Solo hay $ dentro de comillas simples
}

/* Wrapper seguro para expansión con verificación previa */
char	*safe_expand_string(char *str, t_expand_context *ctx)
{
	// Verificación rápida si necesita expansión
	if (!needs_expansion(str))
		return (ft_strdup(str));
		
	// Proceder con expansión completa
	return (expand_string(str, ctx));
}


