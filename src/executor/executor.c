/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/13 16:44:29 by qijin             #+#    #+#             */
/*   Updated: 2026/06/13 16:44:30 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	check_dir_error(char *cmd_name)
{
	struct stat	statbuf;

	if (stat(cmd_name, &statbuf) == 0 && S_ISDIR(statbuf.st_mode))
	{
		if (ft_strchr(cmd_name, '/') || ft_strcmp(cmd_name, ".") == 0
			|| ft_strcmp(cmd_name, "..") == 0)
		{
			ft_putstr_fd(cmd_name, 2);
			ft_putstr_fd(": Is a directory\n", 2);
			exit(126);
		}
	}
}

static void	apply_dup_close(int saved_stdin, int saved_stdout)
{
	fflush(stdout);
	fflush(stderr);
	if (saved_stdin != -1)
	{
		if (dup2(saved_stdin, STDIN_FILENO) == -1)
			perror("dup2");
		if (close(saved_stdin) == -1 && saved_stdin != STDIN_FILENO)
			perror("close");
	}
	if (saved_stdout != -1)
	{
		if (dup2(saved_stdout, STDOUT_FILENO) == -1)
			perror("dup2");
		if (close(saved_stdout) == -1 && saved_stdout != STDOUT_FILENO)
			perror("close");
	}
}

static int	save_stdio(int *stdin_fd, int *stdout_fd)
{
	*stdin_fd = dup(STDIN_FILENO);
	*stdout_fd = dup(STDOUT_FILENO);
	if (*stdin_fd == -1 || *stdout_fd == -1)
	{
		if (*stdin_fd != -1)
			close(*stdin_fd);
		if (*stdout_fd != -1)
			close(*stdout_fd);
		perror("dup");
		return (1);
	}
	return (0);
}

static int	exec_single_builtin(t_data *data, t_cmd *cmd)
{
	int	saved_stdin;
	int	saved_stdout;
	int	res;

	if (save_stdio(&saved_stdin, &saved_stdout))
		return (1);
	if (apply_redirection(cmd) < 0)
		return (apply_dup_close(saved_stdin, saved_stdout), 1);
	res = run_builtin(data, cmd);
	apply_dup_close(saved_stdin, saved_stdout);
	return (res);
}

int	executor(t_data *data)
{
	t_cmd	*cmd;

	cmd = data->cmd_list;
	if (!cmd || !cmd->argv)
		return (0);
	if (!cmd->next && is_builtin(cmd))
		return (exec_single_builtin(data, cmd));
	return (execute_pipeline(data));
}
