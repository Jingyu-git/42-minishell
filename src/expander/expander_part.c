/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_part.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/30 22:16:35 by jingywu           #+#    #+#             */
/*   Updated: 2026/06/30 22:32:59 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	expand_cmd(t_data *data)
{
	t_cmd	*cmd;

	if (!data)
		return ;
	cmd = data->cmd_list;
	while (cmd)
	{
		if (cmd -> argv)
			expand_argv(cmd, data);
		expand_redirs(cmd, data);
		remove_empty_args(cmd);
		cmd = cmd->next;
	}
}

int	val_len(char *str)
{
	int	len;

	len = 0;
	while (str[len] && (ft_isalnum(str[len]) || str[len] == '_'))
		len++;
	return (len);
}

char	*remplace_val(char *str, char *value, int pos, int name_len)
{
	char	*res;
	int		val_len;
	int		new_len;

	val_len = ft_strlen(value);
	new_len = ft_strlen(str) - (name_len + 1) + val_len;
	res = malloc(new_len + 1);
	if (!res)
		return (NULL);
	ft_memcpy(res, str, pos);
	ft_memcpy(res + pos, value, val_len);
	ft_memcpy(res + pos + val_len, str + pos + name_len + 1,
		ft_strlen(str) - pos - name_len - 1);
	res[new_len] = '\0';
	return (res);
}

int	is_empty_quotes(char *str)
{
	if (!str)
		return (0);
	if (ft_strcmp(str, "\"\"") == 0)
		return (1);
	if (ft_strcmp(str, "''") == 0)
		return (1);
	return (0);
}

void	expand_argv(t_cmd	*cmd, t_data *data)
{
	int		i;
	char	*tmp;
	int		keep_empty;

	i = 0;
	if (!cmd || !cmd->argv)
		return ;
	while (cmd->argv && cmd->argv[i])
	{
		keep_empty = is_empty_quotes(cmd->argv[i]);
		tmp = expand_one_word(cmd->argv[i], data);
		if (!tmp)
			return ;
		free(cmd->argv[i]);
		if (tmp[0] == '\0' && keep_empty)
		{
			free(tmp);
			cmd->argv[i] = ft_strdup("\001");
			if (!cmd->argv[i])
				return ;
		}
		else
			cmd->argv[i] = tmp;
		i++;
	}
}
