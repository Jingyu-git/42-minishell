/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstlast.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:35:43 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:13:38 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstlast(t_list *lst)
{
	if (!lst)
	{
		return (NULL);
	}
	while (lst -> next)
	{
		lst = lst ->next;
	}
	return (lst);
}
/*int main ()
{
    t_list *node1 = ft_lstnew("a");
    t_list *node2 = ft_lstnew("b");
    ft_lstadd_front(&node1, node2);

    t_list *last = ft_lstlast(node2);
    printf("%s\n", (char *)last->content);
}*/
