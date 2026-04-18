/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/11 16:12:22 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/22 15:43:43 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t			little_len;
	unsigned int	i;

	i = 0;
	little_len = ft_strlen(little);
	if (little[0] == '\0')
	{
		return ((char *) big);
	}
	while (big[i] && len >= little_len)
	{
		if (ft_strncmp(big, little, little_len) == 0)
			return ((char *) big);
		big++;
		len--;
	}
	return (NULL);
}
