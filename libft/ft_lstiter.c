/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstiter.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:35:40 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:13:34 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstiter(t_list *lst, void (*f)(void *))
{
	if (!lst || !f)
	{
		return ;
	}
	while (lst)
	{
		f(lst -> content);
		lst = lst -> next;
	}
}
/*(void printf_text(void *content)
{
	printf("%s",(char *)content);
}
int main(void)
{
	t_list *node1 = ft_lstnew("Hello");
	ft_lstiter(node1, printf_text);
	return (0);
}*/
