/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 16:00:26 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/22 15:44:36 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/libft.h"

static int	ft_wordmallcopy(char **result, const char *word_start, int len)
{
	*result = malloc(len + 1);
	if (!*result)
		return (0);
	ft_strlcpy(*result, word_start, len + 1);
	return (1);
}

static void	ft_free_split(char **result)
{
	char	**temp;

	temp = result;
	while (*temp)
		free(*temp++);
	free(result);
}

static int	ft_extraction(char **result, const char *s, char c)
{
	int			i;
	const char	*word_start;

	i = 0;
	while (*s)
	{
		while (*s == c)
			s++;
		if (*s)
		{
			word_start = s;
			while (*s && *s != c)
				s++;
			if (!ft_wordmallcopy(&result[i], word_start, s - word_start))
			{
				ft_free_split(result);
				return (0);
			}
			i++;
		}
	}
	result[i] = NULL;
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**result;
	int		word_count;
	int		i;

	if (!s)
		return (NULL);
	word_count = 0;
	i = 0;
	while (s[i])
	{
		if (s[i] != c && (i == 0 || s[i - 1] == c))
			word_count++;
		i++;
	}
	result = malloc((word_count + 1) * sizeof(char *));
	if (!result)
		return (NULL);
	if (!ft_extraction(result, s, c))
		return (NULL);
	return (result);
}
