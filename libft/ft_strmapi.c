/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:36:52 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:15:01 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	size_t	len;
	size_t	i;
	char	*res;

	i = 0;
	len = ft_strlen(s);
	if (!s || !f)
		return (NULL);
	res = (char *)malloc(sizeof(char) * (len + 1));
	if (!res)
	{
		return (NULL);
	}
	while (i < len)
	{
		res[i] = f(i, s[i]);
		i++;
	}
	res[i] = '\0';
	return (res);
}
/*char uppercase(unsigned int i, char c)
{
    (void)i;
    if (c >= 'a' && c <= 'z')
        return (c - 32);
    return c;
}
int main()
{
    char    str[] = "abcdef";
    char    *res;

    res = ft_strmapi(str,uppercase);
    printf("%s", res);
    free(res);
    return 0;
}*/
