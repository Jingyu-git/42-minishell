/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:37:02 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:15:15 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	trouver_set(const char *set, char c)
{
	size_t	i;

	i = 0;
	while (set[i] != '\0')
	{
		if (set[i] == c)
		{
			return (1);
		}
		i++;
	}
	return (0);
}

static int	trouver_start(const char *s1, const char *set)
{
	size_t	start;

	start = 0;
	while (s1[start] && trouver_set(set, s1[start]))
	{
		start++;
	}
	return (start);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	start;
	size_t	end;
	size_t	i;
	char	*res;

	if (!s1 || !set)
		return (NULL);
	end = ft_strlen(s1);
	start = trouver_start(s1, set);
	while (end > start && trouver_set(set, s1[end - 1]))
		end--;
	res = (char *)malloc(end - start + 1);
	if (!res)
		return (NULL);
	i = 0;
	while (start < end)
	{
		res[i] = s1[start];
		i++;
		start++;
	}
	res[i] = '\0';
	return (res);
}
/*int main()
{
    const char str[] = "appbannanapple";
    const char set[] = "apple";
    char *res;

    res= ft_strtrim(str, set);
    printf("%s", res);
    free(res);
    return 0;
}*/
