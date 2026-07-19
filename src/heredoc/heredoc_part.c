/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_part.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/10 20:53:38 by jingywu           #+#    #+#             */
/*   Updated: 2026/07/10 20:53:42 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static void	heredoc_child(int fd[2], t_redir *redir, t_data *data)
{
	close(fd[0]);
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_IGN);
	read_heredoc(fd[1], redir, data);
	close(fd[1]);
	free_cmds(data->cmd_list);
	free_env(data->env_list);
	rl_clear_history();
	exit(0);
}

static int	heredoc_parent(int fd[2], pid_t pid, t_redir *redir,
		t_data *data)
{
	int	status;

	close(fd[1]);
	setup_ignore_signals();
	waitpid(pid, &status, 0);
	setup_interactive_signals();
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		close(fd[0]);
		data->exit_status = 130;
		write(STDOUT_FILENO, "\n", 1);
		return (0);
	}
	if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
	{
		close(fd[0]);
		return (0);
	}
	redir->heredoc_fd = fd[0];
	return (1);
}

int	handle_heredoc(t_redir *redir, t_data *data)
{
	int		fd[2];
	pid_t	pid;

	if (!redir || redir->type != T_HEREDOC)
		return (1);
	if (pipe(fd) == -1)
	{
		perror("pipe");
		return (0);
	}
	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		close(fd[0]);
		close(fd[1]);
		return (0);
	}
	if (pid == 0)
		heredoc_child(fd, redir, data);
	return (heredoc_parent(fd, pid, redir, data));
}
