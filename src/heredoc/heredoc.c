/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/08 21:24:37 by qijin             #+#    #+#             */
/*   Updated: 2026/06/28 17:07:48 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	is_same(char *dest, char *src)
{
	int	i;

	i = 0;
	while (dest[i] && src[i])
	{
		if (dest[i] != src[i])
			return (0);
		i++;
	}
	if (dest[i] == '\0' && src[i] == '\0')
		return (1);
	return (0);
}

char	*handle_heredoc_part(char *line, t_redir *redir, t_data *data)
{
	char	*tmp;

	if (redir->heredoc_expand)
	{
		tmp = expand_variable(line, data);
		free(line);
		return (tmp);
	}
	return (line);
}

void	read_heredoc(int fd, t_redir *redir, t_data *data)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			ft_putstr_fd("minishell: warning: here-document ",
				STDERR_FILENO);
			ft_putstr_fd("delimited by end-of-file\n", STDERR_FILENO);
			break ;
		}
		if (is_same(line, redir->file))
		{
			free(line);
			break ;
		}
		line = handle_heredoc_part(line, redir, data);
		if (!line)
			break ;
		write(fd, line, ft_strlen(line));
		write(fd, "\n", 1);
		free(line);
	}
}
