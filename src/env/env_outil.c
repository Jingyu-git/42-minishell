/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_outil.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 21:42:14 by jingywu           #+#    #+#             */
/*   Updated: 2026/06/27 23:47:42 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	free_env(t_env *env)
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

int	env_set(t_env **env, char *key, char *value)
{
	t_env	*tmp;
	char	*new;

	if (!env || !key)
		return (1);
	tmp = *env;
	while (tmp)
	{
		if (ft_strcmp(tmp-> key, key) == 0)
		{
			if (!value)
				return (1);
			new = ft_strdup(value);
			if (!new)
				return (1);
			free(tmp -> value);
			tmp -> value = new;
			return (0);
		}
		tmp = tmp -> next;
	}
	env_add_back(env, env_new(key, value));
	return (0);
}

void	free_env_node(t_env *node)
{
	if (!node)
		return ;
	free(node->key);
	free(node->value);
	free(node);
}

int	unset_first(t_env **env, char *key)
{
	t_env	*tmp;

	if (!*env)
		return (0);
	if (ft_strcmp((*env)->key, key) != 0)
		return (0);
	tmp = *env;
	*env = (*env)->next;
	free_env_node(tmp);
	return (1);
}

int	env_unset(t_env **env, char *key)
{
	t_env	*current;
	t_env	*prev;

	if (!env || !key || !*env)
		return (1);
	if (unset_first(env, key))
		return (0);
	prev = *env;
	current = prev->next;
	while (current)
	{
		if (ft_strcmp(current-> key, key) == 0)
		{
			prev->next = current->next;
			free(current->key);
			free(current->value);
			free(current);
			return (0);
		}
		prev = current;
		current = current -> next;
	}
	return (0);
}
