/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_var.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/08 22:24:24 by qijin             #+#    #+#             */
/*   Updated: 2026/06/28 16:08:05 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	expand_variable_part(char c, int *single, int *dbl)
{
	if (c == '\'' && !*dbl)
	{
		*single = !*single;
		return (0);
	}
	else if (c == '"' && !*single)
	{
		*dbl = !*dbl;
		return (0);
	}
	else if (c == '$' && !*single)
		return (1);
	else
		return (0);
}

char	*expand_variable(char *str, t_data *data)
{
	int		i;
	int		single;
	int		dbl;
	char	*res;

	if (!str)
		return (NULL);
	res = ft_strdup(str);
	if (!res)
		return (NULL);
	single = 0;
	dbl = 0;
	i = 0;
	while (res[i])
	{
		if (expand_variable_part(res[i], &single, &dbl))
		{
			res = find_dollar(res, &i, data);
			if (!res)
				return (NULL);
		}
		else
			i++;
	}
	return (res);
}

char	*expand_one_word(char *str, t_data *data)
{
	char	*res;
	char	*tmp;

	if (!str)
		return (NULL);
	res = expand_variable(str, data);
	if (!res)
		return (NULL);
	tmp = remove_quotes(res);
	free(res);
	return (tmp);
}

void	expand_redirs(t_cmd	*cmd, t_data *data)
{
	t_redir	*redir;
	char	*tmp;

	if (!cmd)
		return ;
	redir = cmd->redirs;
	while (redir)
	{
		if (redir->file && redir->type != T_HEREDOC)
		{
			tmp = expand_one_word(redir->file, data);
			if (!tmp)
				return ;
			free(redir->file);
			redir->file = tmp;
		}
		redir = redir->next;
	}
}

void	remove_empty_args(t_cmd *cmd)
{
	int	i;
	int	j;

	if (!cmd || !cmd->argv)
		return ;
	i = 0;
	j = 0;
	while (cmd->argv[i])
	{
		if (cmd->argv[i][0] == '\0')
			free(cmd->argv[i]);
		else
		{
			if (ft_strcmp(cmd->argv[i], "\001") == 0)
				cmd->argv[i][0] = '\0';
			cmd->argv[j] = cmd->argv[i];
			j++;
		}
		i++;
	}
	cmd->argv[j] = NULL;
}
