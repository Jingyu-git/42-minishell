/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/26 23:23:13 by jingywu           #+#    #+#             */
/*   Updated: 2026/06/27 23:56:59 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && *s1 == *s2)
	{
		s1++;
		s2++;
	}
	return ((unsigned char) *s1 - (unsigned char) *s2);
}

t_env	*env_new(char *key, char *value)
{
	t_env	*new;

	new = malloc(sizeof(t_env));
	if (!new)
		return (NULL);
	new -> key = ft_strdup(key);
	if (value)
		new -> value = ft_strdup(value);
	else
		new -> value = NULL;
	new -> next = NULL;
	if (!new->key || (value && !new->value))
	{
		free(new->key);
		free(new->value);
		free(new);
		return (NULL);
	}
	return (new);
}

void	env_add_back(t_env **env, t_env *new)
{
	t_env	*tmp;

	if (!*env)
	{
		*env = new;
		return ;
	}
	tmp = *env;
	while (tmp->next)
		tmp = tmp -> next;
	tmp -> next = new;
}

t_env	*init_env(char **envp)
{
	t_env	*env;
	char	*key;
	char	*value;
	int		i;
	int		j;

	i = 0;
	env = NULL;
	while (envp[i])
	{
		j = 0;
		while (envp[i][j] && envp[i][j] != '=')
			j++;
		key = ft_substr(envp[i], 0, j);
		value = ft_strdup(envp[i] + j + 1);
		env_add_back(&env, env_new(key, value));
		free(key);
		free(value);
		i++;
	}
	return (env);
}

char	*env_get(t_env *env, char *key)
{
	while (env)
	{
		if (ft_strcmp(env -> key, key) == 0)
			return (env-> value);
		env = env -> next;
	}
	return (NULL);
}
