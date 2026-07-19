/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_shlvl.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 15:35:27 by jingywu           #+#    #+#             */
/*   Updated: 2026/07/18 15:35:30 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static t_env	*find_env(t_env *env, char *key)
{
	while (env)
	{
		if (ft_strcmp(env->key, key) == 0)
			return (env);
		env = env->next;
	}
	return (NULL);
}

void	update_shlvl(t_env **env)
{
	t_env	*node;
	char	*tmp;
	int		shlvl;

	node = find_env(*env, "SHLVL");
	if (!node)
	{
		env_add_back(env, env_new("SHLVL", "1"));
		return ;
	}
	shlvl = ft_atoi(node->value);
	shlvl++;
	tmp = ft_itoa(shlvl);
	free(node->value);
	node->value = tmp;
}
