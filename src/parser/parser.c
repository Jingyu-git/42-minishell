/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 16:44:58 by qijin             #+#    #+#             */
/*   Updated: 2026/06/12 16:24:50 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

t_redir	*new_redir(int type, char *file)
{
	t_redir	*new;

	new = malloc(sizeof(t_redir));
	if (!new)
		return (NULL);
	new->type = type;
	new->file = ft_strdup(file);
	if (!new->file)
	{
		free(new);
		return (NULL);
	}
	new->heredoc_fd = -1;
	new->heredoc_expand = 0;
	new->next = NULL;
	return (new);
}

void	add_redir(t_cmd *cmd, t_redir *new)
{
	t_redir	*tmp;

	if (!cmd || !new)
		return ;
	if (!cmd->redirs)
	{
		cmd->redirs = new;
		return ;
	}
	tmp = cmd->redirs;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

int	handle_heredocs(t_cmd *current, t_token **tokens)
{
	t_redir	*redir;
	char	*delimiter;
	int		expand;

	*tokens = (*tokens)->next;
	if (!*tokens || (*tokens)->type != T_WORD)
		return (0);
	expand = 1;
	if ((*tokens)->value[0] == '\''
		|| (*tokens)->value[0] == '"')
	{
		expand = 0;
		delimiter = remove_quotes((*tokens)->value);
	}
	else
		delimiter = ft_strdup((*tokens)->value);
	if (!delimiter)
		return (0);
	redir = new_redir(T_HEREDOC, delimiter);
	free(delimiter);
	if (!redir)
		return (0);
	redir->heredoc_expand = expand;
	add_redir(current, redir);
	return (1);
}

int	handle_redir(t_cmd *current, t_token **tokens)
{
	t_token_type	type;
	t_redir			*redir;

	type = (*tokens)->type;
	*tokens = (*tokens)->next;
	if (!*tokens || (*tokens)->type != T_WORD)
		return (0);
	redir = new_redir(type, (*tokens)->value);
	if (!redir)
		return (0);
	add_redir(current, redir);
	return (1);
}

int	parser_part(t_cmd **current, t_token **tokens, t_cmd *head)
{
	if ((*tokens)->type == T_WORD)
		add_args(*current, (*tokens)->value);
	else if ((*tokens)->type == T_PIPE)
	{
		(*current)->next = new_cmd();
		if (!(*current)->next)
			return (free_cmds(head), 0);
		*current = (*current)->next;
	}
	else if ((*tokens)->type == T_REDIR_IN
		|| (*tokens)->type == T_REDIR_OUT || (*tokens)->type == T_APPEND)
	{
		if (!handle_redir(*current, tokens))
			return (free_cmds(head), 0);
	}
	else if ((*tokens)->type == T_HEREDOC)
	{
		if (!handle_heredocs(*current, tokens))
			return (free_cmds(head), 0);
	}
	return (1);
}
