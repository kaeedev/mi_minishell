/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   word_utils_two.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 19:41:06 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/17 19:41:38 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int finalize_word(char *word_content, t_token_state state, t_token **tokens)
{
	if (state != STATE_DEFAULT)
	{
		free(word_content);
		return (-1);
	}
	add_token(tokens, word_content, TOKEN_WORD);
	free(word_content);
	return (0);
}