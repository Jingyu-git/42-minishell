/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:36:29 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 19:27:45 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] == (char)c)
		{
			return ((char *)(s + i));
		}
		i++;
	}
	if ((char)c == '\0')
		return ((char *)(s + i));
	return (NULL);
}
/*int main()
{
    const char str[] = "Hello, World!";
    char ch = 'l';
    char *result;

    result = ft_strchr(str, ch);
    int i = 0;
    while (result[i] != '\0')
    {
        putchar(result[i]);
        i++;
    }
    putchar('\n');
    return 0;
}
*/
