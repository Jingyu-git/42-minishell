/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:36:33 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:14:37 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s)
{
	char	*res;
	size_t	s_len;
	size_t	i;

	i = 0;
	s_len = ft_strlen(s);
	res = (char *)malloc(s_len + 1);
	if (res == NULL)
	{
		return (NULL);
	}
	while (s[i] != '\0')
	{
		res[i] = s[i];
		i++;
	}
	res[i] = '\0';
	return (res);
}

/*int main()
{
    const char str[] = "Hello, World!";
    char *res;
    int i = 0;

    res= ft_strdup(str);
    while (res[i] != '\0')
    {
        printf("%c", res[i]);
        i++;}

    free(res);
    return 0;
}*/
