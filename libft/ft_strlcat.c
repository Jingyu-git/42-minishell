/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 20:36:43 by jingyu            #+#    #+#             */
/*   Updated: 2025/11/26 18:14:49 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	src_len;
	size_t	dst_len;
	size_t	i;

	src_len = 0;
	dst_len = 0;
	i = 0;
	while (src[src_len] != '\0')
		src_len++;
	while (dst[dst_len] != '\0')
		dst_len++;
	if (size <= dst_len)
		return (size + src_len);
	while (i + dst_len < size -1 && src[i] != '\0')
	{
		dst[dst_len + i] = src[i];
		i++;
	}
	dst[dst_len + i] = '\0';
	return (dst_len + src_len);
}
/*int main (void)
{
    char dest[15] = "Hello";
    char dest1[15] = "Hello";
    const char src[15] = "World!";
    const char src1[15] = "World!";
    size_t result = ft_strlcat(dest, src, 3);
    size_t result1 = strlcat(dest1, src1, 3);
    printf("Result: %zu\n", result);
    printf("Result1: %zu\n", result1);
    printf("Destination: %s\n", dest);
    printf("Destination1: %s\n", dest);
    return (0);
}*/
