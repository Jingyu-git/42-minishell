/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 23:36:01 by jingywu           #+#    #+#             */
/*   Updated: 2026/06/30 21:35:24 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_valide(char *arg)
{
	int	i;

	if (!arg || (!ft_isalpha(arg[0]) && arg[0] != '_'))
		return (0);
	i = 1;
	while (arg[i] && arg[i] != '=')
	{
		if (!ft_isalnum(arg[i]) && arg[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

int	has_equal(char *arg)
{
	int	i;

	i = 0;
	while (arg[i])
	{
		if (arg[i] == '=')
			return (1);
		i++;
	}
	return (0);
}

int	print_export(t_env *env)
{
	while (env)
	{
		printf("declare -x %s", env->key);
		if (env->value)
			printf("=\"%s\"", env->value);
		printf("\n");
		env = env->next;
	}
	return (0);
}

int	builtin_export_part(char *argv, t_data *data)
{
	char	*key;
	char	*value;

	if (!is_valide(argv))
	{
		ft_putstr_fd("export: `", 2);
		ft_putstr_fd(argv, 2);
		ft_putendl_fd("': not a valid identifier", 2);
		return (1);
	}
	if (has_equal(argv))
	{
		key = get_export_key(argv);
		value = get_export_value(argv);
		if (!key || !value)
			return (free(key), free(value), 1);
		env_set(&data->env_list, key, value);
		free(key);
		free(value);
		return (0);
	}
	return (env_add_key_only(&data->env_list, argv));
}

int	builtin_export(t_data *data, t_cmd *cmd)
{
	int		i;
	int		status;

	if (!data || !cmd || !cmd->argv)
		return (1);
	if (!cmd->argv[1])
		return (print_export(data->env_list));
	i = 1;
	status = 0;
	while (cmd -> argv[i])
	{
		if (builtin_export_part(cmd->argv[i], data))
			status = 1;
		i++;
	}
	return (status);
}
