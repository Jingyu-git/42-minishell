/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:35:52 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:13:45 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstnew(void *content)
{
	t_list	*new_node;

	new_node = (t_list *)malloc(sizeof(t_list));
	if (!new_node)
	{
		return (NULL);
	}
	new_node ->content = content;
	new_node ->next = NULL;
	return (new_node);
}
/*int main(void)
{
    char *str = "hello";
    t_list *node = ft_lstnew(str);

    printf("content = %s\n", (char *)node->content);
    printf("next = %p\n", node->next);

    return 0;
}*/
