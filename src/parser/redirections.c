/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 11:46:39 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/20 11:46:52 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_token *handle_pipe_token(t_cmd **commands, t_cmd **current_cmd)
{
	add_command_to_list(commands, *current_cmd);
	*current_cmd = create_empty_command();
	return (NULL);
}

t_token *handle_redirect_in_token(t_cmd *current_cmd, t_token *current_token)
{
	current_token = current_token->next;
	if (current_token && current_token->type == TOKEN_WORD)
		current_cmd->input_file = ft_strdup(current_token->content);
	return (current_token);
}

t_token *handle_redirect_out_token(t_cmd *current_cmd, t_token *current_token)
{
	current_token = current_token->next;
	if (current_token && current_token->type == TOKEN_WORD)
	{
		current_cmd->output_file = ft_strdup(current_token->content);
		current_cmd->append_mode = 0;
	}
	return (current_token);
}

t_token *handle_redirect_append_token(t_cmd *current_cmd, t_token *current_token)
{
	current_token = current_token->next;
	if (current_token && current_token->type == TOKEN_WORD)
	{
		current_cmd->output_file = ft_strdup(current_token->content);
		current_cmd->append_mode = 1;
	}
	return (current_token);
}

t_token *handle_heredoc_token(t_cmd *current_cmd, t_token *current_token)
{
	current_token = current_token->next;
	if (current_token && current_token->type == TOKEN_WORD)
		current_cmd->heredoc_delimiter = ft_strdup(current_token->content);
	return (current_token);
}