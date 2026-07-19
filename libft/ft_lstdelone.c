/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:35:37 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:13:30 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstdelone(t_list *lst, void (*del)(void*))
{
	if (!lst || !del)
	{
		return ;
	}
	del (lst ->content);
	free (lst);
}
/*void del_content(void *content)
{
        free(content);
}
int main(void)
{

    t_list *node2 = ft_lstnew(strdup("world"));
    t_list *node1 = ft_lstnew(strdup("hello"));
    ft_lstadd_back(&node1, node2);

    ft_lstdelone(node2, del_content);
    printf("node1->content: %s\n", (char *)node1->content);

}*/
