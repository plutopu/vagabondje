/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 14:29:59 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/22 15:45:05 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	unsigned int	i;
	unsigned char	*memarea;

	i = 0;
	memarea = (unsigned char *)s;
	while (i < n)
	{
		if (memarea[i] == (unsigned char) c)
			return (&memarea[i]);
		i++;
	}
	return (NULL);
}
