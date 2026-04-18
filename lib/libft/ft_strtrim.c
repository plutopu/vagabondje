/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 12:42:44 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/22 15:43:35 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/libft.h"

char	*ft_strtrim(char const *s1, char const *set)
{
	int		start;
	int		end;
	int		new_length;
	char	*result;

	if (!s1 || !set)
		return (NULL);
	start = 0;
	end = ft_strlen(s1) - 1;
	while (s1[start] && ft_strchr(set, s1[start]))
	{
		start++;
	}
	while (end >= start && ft_strchr(set, s1[end]))
	{
		end--;
	}
	new_length = end - start + 1;
	result = malloc(new_length + 1);
	if (!result)
		return (NULL);
	ft_strlcpy(result, s1 + start, new_length + 1);
	return (result);
}
