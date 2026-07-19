/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:35:55 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:13:49 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_lstsize(t_list *lst)
{
	int	count;

	count = 0;
	while (lst)
	{
		count ++;
		lst = lst -> next;
	}
	return (count);
}
/*int main ()
{
    t_list *node1 = ft_lstnew("a");
    t_list *node2 = ft_lstnew("b");
    ft_lstadd_front(&node1, node2);
    printf("%d\n", ft_lstsize(node2));
}*/
