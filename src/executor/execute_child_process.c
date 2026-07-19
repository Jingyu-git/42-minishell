/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_child_process.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/05 18:42:20 by qijin             #+#    #+#             */
/*   Updated: 2026/07/05 18:42:21 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static void	free_tool(t_data *data)
{
	free_cmds(data->cmd_list);
	free_env(data->env_list);
}

static void	check_pre_exec(t_data *data, t_cmd *cmd)
{
	int	res;

	if (!cmd->argv || !cmd->argv[0])
	{
		free_tool(data);
		exit(0);
	}
	if (apply_redirection(cmd) < 0)
	{
		free_tool(data);
		exit(1);
	}
	if (is_builtin(cmd))
	{
		res = run_builtin(data, cmd);
		free_tool(data);
		exit(res);
	}
}

static void	handle_cmd_not_found(t_data *data, char *cmd_name)
{
	ft_putstr_fd(cmd_name, 2);
	ft_putstr_fd(": command not found\n", 2);
	free_tool(data);
	rl_clear_history();
	exit(127);
}

static void	handle_not_exe(t_data *data, char **env_arr, char *path)
{
	perror("execve");
	free_array_n(env_arr, env_size(data->env_list));
	free(path);
	free_tool(data);
	rl_clear_history();
	exit(126);
}

void	execute_child_process(t_data *data, t_cmd *cmd)
{
	char	*path;
	char	**env_arr;

	check_pre_exec(data, cmd);
	check_dir_error(cmd->argv[0]);
	path = get_cmd_path(cmd->argv[0], data->env_list, data);
	if (!path)
		handle_cmd_not_found(data, cmd->argv[0]);
	env_arr = env_to_array(data->env_list);
	if (execve(path, cmd->argv, env_arr) == -1)
		handle_not_exe(data, env_arr, path);
}
