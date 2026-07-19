/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_toupper.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:37:19 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:15:31 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_toupper(int c)
{
	if (c >= 'a' && c <= 'z')
		return (c - 32);
	else
		return (c);
}

/*int main (void)
{
    char c = '1';
    char c1 = '1';
    int result = ft_toupper(c);
    int result1 = toupper(c1);
    printf("%c\n", result);
    printf("%c\n", result1);
    return (0);
}*/
