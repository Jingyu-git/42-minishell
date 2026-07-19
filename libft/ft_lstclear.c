/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:35:35 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:13:25 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*next;
	t_list	*current;

	if (!lst || !del)
	{
		return ;
	}
	current = *lst;
	while (current)
	{
		next = current -> next;
		del (current -> content);
		free (current);
		current = next;
	}
	*lst = NULL;
}
/*void del_content(void *content)
{
        free(content);
}
int main (void)
{
    t_list *node1= ft_lstnew(strdup("hello"));
    t_list *node2 = ft_lstnew(strdup("world"));
    ft_lstadd_back(&node1, node2);

    ft_lstclear(&node1, del_content);
   if (node1 == NULL)
    printf("node1 is NULL\n");
}*/
