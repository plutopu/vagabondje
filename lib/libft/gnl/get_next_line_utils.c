/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/07 10:10:42 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/22 18:55:02 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"

void	*ft_calloc_gnl(size_t nmemb, size_t size)
{
	char			*ptr;
	unsigned int	i;

	if (size > 0 && nmemb > SIZE_MAX / size)
		return (NULL);
	ptr = malloc(nmemb * size);
	if (ptr != NULL)
	{
		i = 0;
		while (i < nmemb)
		{
			*(ptr + i) = '\0';
			i++;
		}
	}
	return (ptr);
}

int	ft_strchr_gnl(const char *s, int c)
{
	unsigned int	i;

	i = 0;
	while (s[i] || (unsigned char)c == '\0')
	{
		if (s[i] == (unsigned char) c)
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strjoin_gnl(char const *s1, char const *s2)
{
	char	*str_cat;
	int		size_all;
	int		i;
	int		j;

	size_all = ft_strlen(s1) + ft_strlen(s2);
	str_cat = (char *)malloc((size_all + 1) * sizeof(char));
	if (str_cat == NULL)
		return (NULL);
	i = 0;
	j = 0;
	while (s1[i] != '\0')
		str_cat[j++] = s1[i++];
	i = 0;
	while (s2[i] != '\0')
		str_cat[j++] = s2[i++];
	str_cat[j] = '\0';
	return (str_cat);
}
