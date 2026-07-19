/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:37:00 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/27 19:00:56 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	int	i;
	int	n;

	i = 0;
	n = -1;
	if (!s)
		return (NULL);
	while (s[i] != '\0')
	{
		if (s[i] == (char)c)
			n = i;
		i++;
	}
	if ((char)c == '\0')
	{
		return ((char *)(s + i));
	}
	if (n != -1)
	{
		return ((char *)(s + n));
	}
	return (NULL);
}
/*int main()
{
    const char str[] = "Hello, World!";
    char ch = 'o';
    char *result;

    result = ft_strrchr(str, ch);
    int i = 0;
    while (result[i] != '\0')
    {
        putchar(result[i]);
        i++;
    }
    putchar('\n');
    return 0;
}*/
