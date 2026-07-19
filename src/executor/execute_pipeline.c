/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/03 15:46:28 by qijin             #+#    #+#             */
/*   Updated: 2026/07/03 15:46:29 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static void	deal_pid_zero(t_data *data, t_cmd *cmd, int pipefd[2], int prev_fd)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if (prev_fd != -1)
	{
		dup2(prev_fd, STDIN_FILENO);
		close(prev_fd);
	}
	if (cmd->next)
	{
		close(pipefd[0]);
		dup2(pipefd[1], STDOUT_FILENO);
		close(pipefd[1]);
	}
	execute_child_process(data, cmd);
}

static int	exec_cme_node(t_data *data, t_cmd *cmd, pid_t *l_pid, int *prev_fd)
{
	int		pipefd[2];
	pid_t	pid;

	if (cmd->next && pipe(pipefd) == -1)
		return (perror("pipe"), 1);
	pid = fork();
	if (pid < 0)
		return (perror("fork"), 1);
	if (pid == 0)
		deal_pid_zero(data, cmd, pipefd, *prev_fd);
	*l_pid = pid;
	if (*prev_fd != -1)
	{
		close(*prev_fd);
		*prev_fd = -1;
	}
	if (cmd->next)
	{
		close(pipefd[1]);
		*prev_fd = pipefd[0];
	}
	return (0);
}

static int	traverse_cmd(t_data *data, t_cmd *cmd, pid_t *last_pid)
{
	int	prev_fd;

	prev_fd = -1;
	while (cmd)
	{
		if (exec_cme_node(data, cmd, last_pid, &prev_fd) == 1)
			return (1);
		cmd = cmd->next;
	}
	if (prev_fd != -1)
		close(prev_fd);
	return (0);
}

static int	return_status(pid_t last_pid)
{
	int	status;

	status = 0;
	if (last_pid != -1)
	{
		waitpid(last_pid, &status, 0);
		while (wait(NULL) > 0)
			;
		setup_interactive_signals();
		if (WIFEXITED(status))
			return (WEXITSTATUS(status));
		if (WIFSIGNALED(status))
		{
			if (WTERMSIG(status) == SIGINT)
				write(1, "\n", 1);
			else if (WTERMSIG(status) == SIGQUIT)
				write(1, "Quit (core dumped)\n", 19);
			return (128 + WTERMSIG(status));
		}
	}
	setup_interactive_signals();
	return (0);
}

int	execute_pipeline(t_data *data)
{
	t_cmd	*cmd;
	pid_t	last_pid;

	cmd = data->cmd_list;
	last_pid = -1;
	setup_ignore_signals();
	if (traverse_cmd(data, cmd, &last_pid) == 1)
		return (1);
	return (return_status(last_pid));
}
