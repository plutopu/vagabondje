/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mapchecker_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 14:41:21 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/25 06:54:32 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "solong.h"

size_t	line_length(char *line)
{
	size_t	length;

	length = ft_strlen(line);
	if (length > 0 && line[length - 1] == '\n')
		return (length - 1);
	return (length);
}

int	count_anything(char **map, char c)
{
	int	x;
	int	y;
	int	count;

	y = 0;
	count = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == c)
				count++;
			x++;
		}
		y++;
	}
	return (count);
}

bool	allowed_chars(char **map)
{
	int	x;
	int	y;

	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] != 'C' && map[y][x] != 'E'
				&& map[y][x] != '1' && map[y][x] != '0'
					&& map[y][x] != 'P' && map[y][x] != '\n')
				return (true);
			x++;
		}
		y++;
	}
	return (false);
}

int	check_and_count_chars(char **map)
{
	if (allowed_chars(map))
		return (ft_printf(ERR FORMAT), 0);
	else if (count_anything(map, 'P') != 1)
		return (ft_printf(ERR PLAYER), 0);
	else if (count_anything(map, 'C') < 1)
		return (ft_printf(ERR NOITEMS), 0);
	else if (count_anything(map, 'E') < 1)
		return (ft_printf(ERR NOEXIT), 0);
	else if (count_anything(map, 'E') > 1)
		return (ft_printf(ERR MANYEXITS), 0);
	return (1);
}

void	map_height(char **map, t_satchel *satchel)
{
	int	y;

	y = 0;
	satchel->map_height = 0;
	while (map[y])
	{
		satchel->map_height += 1;
		y++;
	}
}
