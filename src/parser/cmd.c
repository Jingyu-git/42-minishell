/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 22:10:25 by qijin             #+#    #+#             */
/*   Updated: 2026/06/26 22:25:39 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

t_cmd	*new_cmd(void)
{
	t_cmd	*cmd;

	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->argv = NULL;
	cmd->next = NULL;
	cmd->redirs = NULL;
	return (cmd);
}

void	add_cmd(t_cmd **list, t_cmd *new)
{
	t_cmd	*tmp;

	if (!*list)
	{
		*list = new;
		return ;
	}
	tmp = *list;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

int	count_args(char **argv)
{
	int	count;

	count = 0;
	if (!argv)
		return (0);
	while (argv[count])
		count++;
	return (count);
}

int	add_args(t_cmd *cmd, char *word)
{
	int		num;
	char	**new;
	int		i;

	num = count_args(cmd->argv);
	i = 0;
	new = malloc(sizeof(char *) * (num + 2));
	if (!new)
		return (0);
	while (i < num)
	{
		new[i] = cmd->argv[i];
		i++;
	}
	new[i] = ft_strdup(word);
	new[i + 1] = NULL;
	free(cmd->argv);
	cmd->argv = new;
	return (1);
}

void	free_redirs(t_redir *redirs)
{
	t_redir	*tmp;

	while (redirs)
	{
		tmp = redirs->next;
		if (redirs->heredoc_fd != -1)
			close(redirs->heredoc_fd);
		free(redirs->file);
		free(redirs);
		redirs = tmp;
	}
}
