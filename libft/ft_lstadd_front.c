/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:35:32 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:13:20 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_front(t_list **lst, t_list *new)
{
	if (!new)
	{
		return ;
	}
	new ->next = *lst;
	*lst = new;
}

/*int main (void)
{
    t_list *head = NULL;
    t_list *node1 = ft_lstnew("hello");
    t_list *node2 = ft_lstnew("world");

    ft_lstadd_front(&head, node1);
    ft_lstadd_front(&head, node2);
    t_list *tmp = head;
    while (tmp)
    {
        printf("%s\n", (char *)tmp->content);
        tmp = tmp->next;
    }
    return 0;

}*/
