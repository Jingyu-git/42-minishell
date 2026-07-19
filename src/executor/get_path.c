/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_path.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/03 15:05:40 by qijin             #+#    #+#             */
/*   Updated: 2026/07/03 15:05:42 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static char	*deal_route(char *cmd, t_data *data)
{
	if (access(cmd, F_OK) != 0)
	{
		perror(cmd);
		free_cmds(data->cmd_list);
		free_env(data->env_list);
		rl_clear_history();
		exit(127);
	}
	if (access(cmd, X_OK) != 0)
	{
		perror(cmd);
		free_cmds(data->cmd_list);
		free_env(data->env_list);
		rl_clear_history();
		exit(126);
	}
	return (ft_strdup(cmd));
}

static void	fill_paths(char **paths, char *path_env, size_t len)
{
	size_t	i;
	size_t	start;
	size_t	count;

	i = 0;
	start = 0;
	count = 0;
	while (i <= len)
	{
		if (i == len || path_env[i] == ':')
		{
			if (i > start)
				paths[count++] = ft_substr(path_env, start, i - start);
			else
				paths[count++] = ft_strdup(".");
			start = i + 1;
		}
		i++;
	}
	paths[count] = NULL;
}

static char	**split_path_env(char *path_env)
{
	char	**paths;
	size_t	len;

	if (!path_env || ft_strlen(path_env) == 0)
		return (NULL);
	len = ft_strlen(path_env);
	paths = (char **)malloc(sizeof(char *) * (len + 2));
	if (!paths)
		return (NULL);
	fill_paths(paths, path_env, len);
	return (paths);
}

static char	*get_full_path(char *cmd, char **paths)
{
	char	*part_path;
	char	*full_path;
	int		i;

	i = -1;
	while (paths[++i])
	{
		part_path = ft_strjoin(paths[i], "/");
		full_path = ft_strjoin(part_path, cmd);
		free(part_path);
		if (access(full_path, X_OK) == 0)
		{
			free_split(paths);
			return (full_path);
		}
		free(full_path);
	}
	free_split(paths);
	return (NULL);
}

char	*get_cmd_path(char *cmd, t_env *env_list, t_data *data)
{
	char	*path_env;
	char	**paths;

	if (!cmd)
		return (NULL);
	if (ft_strchr(cmd, '/'))
		return (deal_route(cmd, data));
	path_env = env_get(env_list, "PATH");
	if (!path_env || ft_strlen(path_env) == 0)
		return (NULL);
	paths = split_path_env(path_env);
	if (!paths)
		return (NULL);
	return (get_full_path(cmd, paths));
}
