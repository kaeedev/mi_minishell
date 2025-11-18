/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 11:15:48 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/20 11:28:23 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_cmd *create_empty_command(void)
{
	t_cmd *cmd;

	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);

	cmd->args = NULL;
	cmd->input_file = NULL;
	cmd->output_file = NULL;
	cmd->append_mode = 0;
	cmd->heredoc_delimiter = NULL;
	cmd->next = NULL;

	return (cmd);
}

int count_arguments(char **args)
{
	int count;

	count = 0;
	if (args)
	{
		while (args[count])
			count++;
	}
	return (count);
}

char **copy_arguments(char **old_args, int count)
{
	char **new_args;
	int i;

	new_args = malloc(sizeof(char *) * (count + 2));
	if (!new_args)
		return (NULL);
	i = 0;
	if (old_args)
	{
		while (i < count)
		{
			new_args[i] = old_args[i];
			i++;
		}
		free(old_args);
	}
	return (new_args);
}

int add_argument_to_command(t_cmd *cmd, char *arg)
{
	char **new_args;
	int count;

	count = count_arguments(cmd->args);
	new_args = copy_arguments(cmd->args, count);
	if (!new_args)
		return (-1);
	new_args[count] = ft_strdup(arg);
	new_args[count + 1] = NULL;
	cmd->args = new_args;
	return (0);
}

void add_command_to_list(t_cmd **commands, t_cmd *new_cmd)
{
	t_cmd *current;

	if (!*commands)
	{
		*commands = new_cmd;
		return;
	}

	current = *commands;
	while (current->next)
		current = current->next;

	current->next = new_cmd;
}
