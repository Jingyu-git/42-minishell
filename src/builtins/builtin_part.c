/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_part.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 23:09:19 by jingywu           #+#    #+#             */
/*   Updated: 2026/06/28 17:20:51 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	builtin_env(t_data *data)
{
	t_env	*env;

	env = data->env_list;
	while (env)
	{
		if (env->value)
			printf("%s=%s\n", env->key, env->value);
		env = env->next;
	}
	data->exit_status = 0;
	return (0);
}

int	count_argv(t_cmd *cmd)
{
	int	i;

	i = 1;
	while (cmd->argv[i])
		i++;
	return (i);
}

char	*find_cd_path(t_data *data, t_cmd *cmd)
{
	if (!cmd->argv[1])
		return (env_get(data->env_list, "HOME"));
	return (cmd->argv[1]);
}

void	update_pwd(t_data *data, char *oldpwd)
{
	char	*newpwd;

	newpwd = getcwd(NULL, 0);
	if (!newpwd)
	{
		perror("cd");
		if (oldpwd)
			free(oldpwd);
		return ;
	}
	if (oldpwd)
		env_set(&data->env_list, "OLDPWD", oldpwd);
	env_set(&data->env_list, "PWD", newpwd);
	free(oldpwd);
	free(newpwd);
}

int	builtin_cd(t_data *data, t_cmd *cmd)
{
	char	*path;
	char	*oldpwd;

	if (count_argv(cmd) > 2)
	{
		ft_putendl_fd("cd: too many arguments", 2);
		return (1);
	}
	path = find_cd_path(data, cmd);
	if (!path)
	{
		printf("cd: HOME not set\n");
		return (1);
	}
	oldpwd = get_oldpwd(data);
	if (chdir(path) == -1)
	{
		perror("cd");
		free(oldpwd);
		return (1);
	}
	update_pwd(data, oldpwd);
	return (0);
}
