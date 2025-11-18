/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_cmd_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 11:49:52 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 12:23:21 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Expande heredoc delimiter si existe */
void	expand_heredoc_delimiter(t_cmd *cmd, t_expand_context *ctx)
{
	char	*expanded_delimiter;
	
	if (!cmd || !ctx || !cmd->heredoc_delimiter)
		return;
		
	expanded_delimiter = safe_expand_string(cmd->heredoc_delimiter, ctx);
	if (expanded_delimiter)
	{
		free(cmd->heredoc_delimiter);
		cmd->heredoc_delimiter = expanded_delimiter;
	}
}



