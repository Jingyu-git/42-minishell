/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tolower.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:37:16 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:15:27 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_tolower(int c)
{
	if (c >= 'A' && c <= 'Z')
	{
		return (c + 32);
	}
	else
	{
		return (c);
	}
}

/*int main (void)
{
    char c = '!';
    char c1 = '!';
    int result = ft_tolower(c);
    int result1 = tolower(c1);
    printf("%c\n", result);
    printf("%c\n", result1);
    return (0);
}*/
