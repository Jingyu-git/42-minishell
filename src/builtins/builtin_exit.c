/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/28 21:10:30 by jingywu           #+#    #+#             */
/*   Updated: 2026/06/28 21:12:41 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_numeric(char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (0);
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

void	free_env_list(t_env *env)
{
	t_env	*tmp;

	while (env)
	{
		tmp = env->next;
		free(env->key);
		free(env->value);
		free(env);
		env = tmp;
	}
}

void	free_data(t_data *data)
{
	if (!data)
		return ;
	if (data->cmd_list)
		free_cmds(data->cmd_list);
	if (data->env_list)
		free_env_list(data->env_list);
}

int	builtin_exit(t_data *data, t_cmd *cmd)
{
	int	status;

	status = 0;
	printf("exit\n");
	if (cmd -> argv[1])
	{
		if (!is_numeric(cmd -> argv[1]))
		{
			ft_putstr_fd("minishell: exit: ", 2);
			ft_putstr_fd(cmd->argv[1], 2);
			ft_putendl_fd(": numeric argument required", 2);
			free_data(data);
			exit(2);
		}
		if (cmd->argv[2])
		{
			ft_putendl_fd("minishell: exit: too many arguments", 2);
			return (1);
		}
		status = ft_atoi(cmd->argv[1]);
	}
	free_data(data);
	exit(status % 256);
}
