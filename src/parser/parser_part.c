/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <jingywu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 16:44:58 by jingywu           #+#    #+#             */
/*   Updated: 2026/06/12 16:24:50 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

t_cmd	*parser(t_token *tokens)
{
	t_cmd	*head;
	t_cmd	*current;

	if (!tokens)
		return (NULL);
	head = new_cmd();
	if (!head)
		return (NULL);
	current = head;
	while (tokens)
	{
		if (!parser_part(&current, &tokens, head))
			return (NULL);
		tokens = tokens->next;
	}
	return (head);
}
