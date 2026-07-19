/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   apply_redirection.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/03 15:29:51 by qijin             #+#    #+#             */
/*   Updated: 2026/07/03 15:29:53 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static int	open_redir_fd(t_redir *redir)
{
	if (redir->type == T_REDIR_IN)
		return (open(redir->file, O_RDONLY));
	if (redir->type == T_REDIR_OUT)
		return (open(redir->file,
				O_WRONLY | O_CREAT | O_TRUNC, 0644));
	if (redir->type == T_APPEND)
		return (open(redir->file,
				O_WRONLY | O_CREAT | O_APPEND, 0644));
	if (redir->type == T_HEREDOC)
		return (redir->heredoc_fd);
	return (-1);
}

static int	dup_redir_fd(t_redir *redir, int fd)
{
	int	target_fd;

	if (redir->type == T_REDIR_IN
		|| redir->type == T_HEREDOC)
		target_fd = STDIN_FILENO;
	else
		target_fd = STDOUT_FILENO;
	if (dup2(fd, target_fd) == -1)
	{
		perror("dup2");
		close(fd);
		return (-1);
	}
	return (0);
}

static int	handle_one_redir(t_redir *redir)
{
	int	fd;

	fd = open_redir_fd(redir);
	if (fd < 0)
	{
		if (redir->type != T_HEREDOC)
			perror(redir->file);
		return (-1);
	}
	if (dup_redir_fd(redir, fd) < 0)
		return (-1);
	close(fd);
	if (redir->type == T_HEREDOC)
		redir->heredoc_fd = -1;
	return (0);
}

static int	traverse_redir(t_redir *redir)
{
	while (redir)
	{
		if (handle_one_redir(redir) < 0)
			return (-1);
		redir = redir->next;
	}
	return (0);
}

int	apply_redirection(t_cmd *cmd)
{
	if (traverse_redir(cmd->redirs) < 0)
		return (-1);
	return (0);
}
