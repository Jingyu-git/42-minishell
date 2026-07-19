/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jingywu <<marvin@42.fr>>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 18:12:30 by jingywu           #+#    #+#             */
/*   Updated: 2025/11/26 18:12:32 by jingywu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*ptr;
	size_t	total_size;

	total_size = nmemb * size;
	if (nmemb == 0 || size == 0)
	{
		ptr = malloc(0);
		return (ptr);
	}
	if (total_size / nmemb != size)
	{
		return (NULL);
	}
	ptr = malloc(total_size);
	if (ptr == NULL)
		return (NULL);
	ft_bzero(ptr, total_size);
	return (ptr);
}

/*int main()
{
    size_t nmemb = 5;
    size_t size = 4;
    size_t i = 0;

    int *arr = (int *)ft_calloc(nmemb, size);
    while(i < nmemb)
    {
        printf("%d ", arr[i]);
        i++;
    }

    free(arr);
    return 0;
}*/
