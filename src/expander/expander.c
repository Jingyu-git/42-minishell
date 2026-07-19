/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/07 20:13:04 by qijin             #+#    #+#             */
/*   Updated: 2026/06/28 17:05:29 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	remove_quotes_part(char c, int *dbl, int *single)
{
	if (c == '\'' && !*dbl)
	{
		*single = !*single;
		return (1);
	}
	else if (c == '\"' && !*single)
	{
		*dbl = !*dbl;
		return (1);
	}
	else
		return (0);
}

char	*remove_quotes(char *str)
{
	int		i;
	int		j;
	int		single;
	int		dbl;
	char	*new;

	i = 0;
	j = 0;
	single = 0;
	dbl = 0;
	if (!str)
		return (NULL);
	new = malloc(ft_strlen(str) + 1);
	if (!new)
		return (NULL);
	while (str[i])
	{
		if (!remove_quotes_part(str[i], &dbl, &single))
			new[j++] = str[i];
		i++;
	}
	new[j] = '\0';
	return (new);
}

char	*expand_exit_status(char *res, int *i, t_data *data)
{
	char	*value;
	char	*tmp;
	int		len;

	value = ft_itoa(data->exit_status);
	if (!value)
		return (NULL);
	tmp = remplace_val(res, value, *i, 1);
	len = ft_strlen(value);
	free(value);
	free(res);
	if (!tmp)
		return (NULL);
	*i += len;
	return (tmp);
}

char	*find_dollar(char *res, int *i, t_data *data)
{
	char	*name;
	char	*value;
	char	*tmp;
	int		len;

	if (res[*i + 1] == '?')
		return (expand_exit_status(res, i, data));
	len = val_len(res + *i + 1);
	if (len == 0)
	{
		(*i)++;
		return (res);
	}
	name = ft_substr(res, *i + 1, len);
	value = env_get(data->env_list, name);
	free(name);
	if (!value)
		value = "";
	tmp = remplace_val(res, value, *i, len);
	if (!tmp)
		return (free(res), NULL);
	free(res);
	res = tmp;
	*i += ft_strlen(value);
	return (res);
}
