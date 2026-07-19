/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_array.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 22:22:46 by jingywu           #+#    #+#             */
/*   Updated: 2026/06/27 23:50:44 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	env_size(t_env *env)
{
	int	count;

	count = 0;
	while (env)
	{
		count++;
		env = env->next;
	}
	return (count);
}

char	*env_join(char *key, char *value)
{
	char	*res;
	char	*tmp;

	if (!key || !value)
		return (NULL);
	tmp = ft_strjoin(key, "=");
	if (!tmp)
		return (NULL);
	res = ft_strjoin(tmp, value);
	free(tmp);
	if (!res)
		return (NULL);
	return (res);
}

void	free_array_n(char **res, int i)
{
	if (!res)
		return ;
	while (i >= 0)
	{
		free(res[i]);
		i--;
	}
	free(res);
}

char	**env_to_array(t_env *env)
{
	int		count;
	int		i;
	char	**res;
	t_env	*tmp;

	count = env_size(env);
	res = malloc(sizeof(char *) * (count + 1));
	if (!res)
		return (NULL);
	tmp = env;
	i = 0;
	while (tmp)
	{
		res[i] = env_join(tmp -> key, tmp -> value);
		if (!res[i])
		{
			free_array_n(res, i - 1);
			return (NULL);
		}
		tmp = tmp->next;
		i++;
	}
	res[i] = NULL;
	return (res);
}

int	env_add_key_only(t_env **env, char *key)
{
	t_env	*tmp;

	if (!env || !key)
		return (1);
	tmp = *env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0)
			return (0);
		tmp = tmp->next;
	}
	env_add_back(env, env_new(key, NULL));
	return (0);
}
