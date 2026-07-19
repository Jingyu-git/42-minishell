/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:35:58 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:13:53 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	const unsigned char	*str;
	size_t				i;

	i = 0;
	str = s;
	while (i < n)
	{
		if (str[i] == (unsigned char)c)
		{
			return ((void *)(str + i));
		}
		i++;
	}
	return (NULL);
}
/*int main()
{
    const char str[] = "HelloWorld";
    int ch = 'o';
    size_t n = 10;
    char *result;
    int i = 0;

    result = (char *)ft_memchr(str, ch, n);

    while ( result[i] != '\0')
    {
        printf("%c", result[i]);
        i++;
    }
}*/
