/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qijin <qijin@learner.42.tech>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 22:53:45 by qijin             #+#    #+#             */
/*   Updated: 2026/06/12 20:59:00 by qijin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	extract_quote(char *line, int *i)
{
	char	quote;

	quote = line[*i];
	(*i)++;
	while (line[*i] && line[*i] != quote)
		(*i)++;
	if (line[*i] == quote)
	{
		(*i)++;
		return (1);
	}
	return (0);
}

char	*extract_word(char *line, int *i)
{
	int	j;
	int	start;
	int	quote_closed;

	start = *i;
	j = *i;
	while (line[j] && !ft_isspace(line[j])
		&& line[j] != '|' && line[j] != '<' && line[j] != '>')
	{
		if (line[j] == '\'' || line[j] == '"')
		{
			quote_closed = extract_quote(line, &j);
			if (!quote_closed)
				return (NULL);
		}
		else
			j++;
	}
	*i = j;
	return (ft_substr(line, start, j - start));
}

int	ft_isspace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n'
		|| c == '\v' || c == '\f' || c == '\r');
}

t_token	*lexer(char *line)
{
	t_token	*tokens;
	int		i;

	tokens = NULL;
	i = 0;
	while (line[i])
	{
		while (ft_isspace(line[i]))
			i++;
		if (handle_pipe(line, &i, &tokens))
			continue ;
		if (handle_operator(line, &i, &tokens))
			continue ;
		if (!handle_word(line, &i, &tokens))
		{
			printf("Error: Unmatched quote in input\n");
			return (NULL);
		}
	}
	return (tokens);
}
