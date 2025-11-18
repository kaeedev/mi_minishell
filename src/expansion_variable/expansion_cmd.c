/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_cmd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 11:48:41 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 11:49:42 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Cuenta el número de argumentos en un array */
int	count_args(char **args)
{
	int	count;
	
	if (!args)
		return (0);
		
	count = 0;
	while (args[count])
		count++;
		
	return (count);
}

/* Expande todos los argumentos de un comando */
char	**expand_args_array(char **args, t_expand_context *ctx)
{
	char	**expanded_args;
	int		arg_count;
	int		i;
	
	if (!args || !ctx)
		return (NULL);
	arg_count = count_args(args);
	expanded_args = malloc(sizeof(char *) * (arg_count + 1));
	if (!expanded_args)
		return (NULL);
	i = 0;
	while (i < arg_count)
	{
		expanded_args[i] = safe_expand_string(args[i], ctx);
		if (!expanded_args[i])
		{
			while (--i >= 0)
				free(expanded_args[i]);
			free(expanded_args);
			return (NULL);
		}
		i++;
	}
	expanded_args[i] = NULL;
	return (expanded_args);
}

/* Expande un archivo de redirección si existe */
char	*expand_redirect_file(char *filename, t_expand_context *ctx)
{
	if (!filename)
		return (NULL);
		
	return (safe_expand_string(filename, ctx));
}

/* Expande todos los archivos de redirección de un comando */
void	expand_command_redirections(t_cmd *cmd, t_expand_context *ctx)
{
	char	*expanded_file;
	
	if (!cmd || !ctx)
		return;
		
	// Expandir input file
	if (cmd->input_file)
	{
		expanded_file = expand_redirect_file(cmd->input_file, ctx);
		if (expanded_file)
		{
			free(cmd->input_file);
			cmd->input_file = expanded_file;
		}
	}
	// Expandir output file
	if (cmd->output_file)
	{
		expanded_file = expand_redirect_file(cmd->output_file, ctx);
		if (expanded_file)
		{
			free(cmd->output_file);
			cmd->output_file = expanded_file;
		}
	}
}

/* Función principal: expande todos los argumentos de un comando */
void	expand_command_args(t_cmd *cmd, t_expand_context *ctx)
{
	char	**expanded_args;
	
	if (!cmd || !ctx)
		return;
		
	// Expandir argumentos del comando
	if (cmd->args)
	{
		expanded_args = expand_args_array(cmd->args, ctx);
		if (expanded_args)
		{
			free_command_args(cmd->args); // Liberar args originales
			cmd->args = expanded_args;
		}
	}
	
	// Expandir archivos de redirección
	expand_command_redirections(cmd, ctx);
	
	// Expandir heredoc delimiter
	expand_heredoc_delimiter(cmd, ctx);
}