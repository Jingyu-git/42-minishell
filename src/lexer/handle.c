/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/12 12:25:54 by jingywu           #+#    #+#             */
/*   Updated: 2026/06/26 22:20:44 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	handle_operator(char *line, int *i, t_token **tokens)
{
	if (line[*i] == '>' && line[*i + 1] == '>')
	{
		add_token(tokens, new_token(">>", T_APPEND));
		*i += 2;
	}
	else if (line[*i] == '<' && line[*i + 1] == '<')
	{
		add_token(tokens, new_token("<<", T_HEREDOC));
		*i += 2;
	}
	else if (line[*i] == '>')
	{
		add_token(tokens, new_token(">", T_REDIR_OUT));
		(*i)++;
	}
	else if (line[*i] == '<')
	{
		add_token(tokens, new_token("<", T_REDIR_IN));
		(*i)++;
	}
	else
		return (0);
	return (1);
}

int	handle_pipe(char *line, int *i, t_token **tokens)
{
	if (line[*i] == '|')
	{
		add_token(tokens, new_token("|", T_PIPE));
		(*i)++;
	}
	else
		return (0);
	return (1);
}

int	handle_word(char *line, int *i, t_token **tokens)
{
	char	*word;

	word = extract_word(line, i);
	if (!word)
		return (0);
	add_token(tokens, new_token(word, T_WORD));
	free(word);
	return (1);
}
