/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/22 00:06:25 by qijin             #+#    #+#             */
/*   Updated: 2026/06/28 21:15:57 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	builtin_echo(t_cmd *cmd)
{
	int	i;
	int	newline;

	i = 1;
	newline = 1;
	while (cmd -> argv[i] && is_n_option(cmd -> argv[i]))
	{
		newline = 0;
		i++;
	}
	while (cmd -> argv[i])
	{
		printf("%s", cmd -> argv[i]);
		if (cmd -> argv[i + 1])
			printf(" ");
		i++;
	}
	if (newline)
		printf("\n");
	return (0);
}

int	builtin_pwd(void)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!cwd)
	{
		perror("pwd");
		return (1);
	}
	printf("%s\n", cwd);
	free(cwd);
	return (0);
}

int	builtin_unset(t_data *data, t_cmd *cmd)
{
	int	i;

	i = 1;
	while (cmd -> argv[i])
	{
		if (!is_valide(cmd -> argv[i]))
		{
			ft_putstr_fd("unset: `", 2);
			ft_putstr_fd(cmd->argv[i], 2);
			ft_putendl_fd("': not a valid identifier", 2);
		}
		else
			env_unset(&data -> env_list, cmd -> argv[i]);
		i++;
	}
	return (0);
}

int	is_builtin(t_cmd *cmd)
{
	if (!cmd || !cmd -> argv || !cmd->argv[0])
		return (0);
	if (ft_strcmp(cmd -> argv[0], "echo") == 0)
		return (1);
	if (ft_strcmp(cmd -> argv[0], "cd") == 0)
		return (1);
	if (ft_strcmp(cmd -> argv[0], "pwd") == 0)
		return (1);
	if (ft_strcmp(cmd -> argv[0], "export") == 0)
		return (1);
	if (ft_strcmp(cmd -> argv[0], "unset") == 0)
		return (1);
	if (ft_strcmp(cmd -> argv[0], "env") == 0)
		return (1);
	if (ft_strcmp(cmd -> argv[0], "exit") == 0)
		return (1);
	return (0);
}

int	run_builtin(t_data *data, t_cmd *cmd)
{
	if (!cmd || !cmd->argv || !cmd->argv[0])
		return (1);
	if (ft_strcmp(cmd->argv[0], "echo") == 0)
		return (builtin_echo(cmd));
	if (ft_strcmp(cmd->argv[0], "cd") == 0)
		return (builtin_cd(data, cmd));
	if (ft_strcmp(cmd->argv[0], "pwd") == 0)
		return (builtin_pwd());
	if (ft_strcmp(cmd->argv[0], "export") == 0)
		return (builtin_export(data, cmd));
	if (ft_strcmp(cmd->argv[0], "unset") == 0)
		return (builtin_unset(data, cmd));
	if (ft_strcmp(cmd->argv[0], "env") == 0)
		return (builtin_env(data));
	if (ft_strcmp(cmd->argv[0], "exit") == 0)
		return (builtin_exit(data, cmd));
	return (1);
}
