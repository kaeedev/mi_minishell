/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 11:13:44 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 11:20:53 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int syntax_error(char *message)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(message, STDERR_FILENO);
	ft_putchar_fd('\n', STDERR_FILENO);
	return (0);
}

int is_redirection_token(t_token_type type)
{
	return (type == TOKEN_REDIRECT_IN ||
			type == TOKEN_REDIRECT_OUT ||
			type == TOKEN_REDIRECT_APPEND ||
			type == TOKEN_HEREDOC);
}

void free_command_args(char **args)
{
	int i;

	if (!args)
		return;
	i = 0;
	while (args[i])
	{
		free(args[i]);
		i++;
	}
	free(args);
}

void free_command_files(t_cmd *cmd)
{
	if (cmd->input_file)
		free(cmd->input_file);
	if (cmd->output_file)
		free(cmd->output_file);
	if (cmd->heredoc_delimiter)
		free(cmd->heredoc_delimiter);
}

void free_single_command(t_cmd *cmd)
{
	if (!cmd)
		return;
	free_command_args(cmd->args);
	free_command_files(cmd);
	free(cmd);
}

