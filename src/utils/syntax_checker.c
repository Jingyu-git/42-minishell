/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_checker.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/09 23:50:00 by qijin             #+#    #+#             */
/*   Updated: 2026/06/12 21:00:05 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_special(t_token_type s)
{
	return (s == T_REDIR_IN || s == T_REDIR_OUT
		|| s == T_APPEND || s == T_HEREDOC);
}

int	check_pipe(t_token *current)
{
	if (current->type != T_PIPE)
		return (0);
	if (!current->next || current->next->type == T_PIPE)
	{
		printf("Syntax error: unexpected token '|'\n");
		return (1);
	}
	return (0);
}

int	check_redir(t_token *current)
{
	if (!is_special(current->type))
		return (0);
	if (!current->next || current->next->type != T_WORD)
	{
		printf("Syntax error near redirection\n");
		return (1);
	}
	return (0);
}

int	check_syntax(t_token *tokens)
{
	t_token	*current;

	if (!tokens)
		return (0);
	current = tokens;
	if (current -> type == T_PIPE)
	{
		printf("Syntax error: unexpected token '|'\n");
		return (1);
	}
	while (current)
	{
		if (check_pipe(current))
			return (1);
		if (check_redir(current))
			return (1);
		current = current -> next;
	}
	return (0);
}
