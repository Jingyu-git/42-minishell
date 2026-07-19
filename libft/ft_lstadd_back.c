/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:35:29 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:13:14 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*last_node;

	if (!new)
	{
		return ;
	}
	if (!(*lst))
	{
		*lst = new;
		return ;
	}
	last_node = ft_lstlast(*lst);
	last_node -> next = new;
}
/*int main (void)
{
    t_list *node1 = ft_lstnew("hello");
    t_list *node2 = ft_lstnew("world");
    ft_lstadd_back(&node1, node2);
    while (node1)
    {
        printf("%s\n", (char*) node1 ->content);
        node1 = node1 ->next;
    }


}*/
