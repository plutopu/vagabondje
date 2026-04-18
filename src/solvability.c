/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solvability.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 21:25:45 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/25 06:51:10 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "solong.h"

void	find_v(char **map, t_satchel *satchel)
{
	int	x;
	int	y;

	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'P')
			{
				satchel->vagabox = x;
				satchel->vagaboy = y;
				return ;
			}
			x++;
		}
		y++;
	}
}

int	**alloc_copy_map(t_satchel *satchel)
{
	int	**visited;
	int	*block;
	int	i;

	visited = malloc(satchel->map_height * sizeof(int *));
	if (!visited)
		return (NULL);
	block = ft_calloc(satchel->map_height * satchel->map_width, sizeof(int));
	if (!block)
		return (free(visited), NULL);
	i = 0;
	while (i < satchel->map_height)
	{
		visited[i] = block + i * satchel->map_width;
		i++;
	}
	return (visited);
}

int	pathfinder(char **map, t_satchel *satchel)
{
	int	**visited;

	map_height(map, satchel);
	satchel->map_width = ft_strlen(map[0]);
	visited = alloc_copy_map(satchel);
	if (!visited)
		return (0);
	find_v(map, satchel);
	satchel->path_found = 0;
	depth_search(map, visited, satchel);
	if (!(satchel->path_found == satchel->total_items + 1))
	{
		free(visited[0]);
		free(visited);
		visited = NULL;
		ft_printf(ERR NOPATH);
		return (0);
	}
	free(visited[0]);
	free(visited);
	visited = NULL;
	return (1);
}

void	depth_search(char **map, int **visited, t_satchel *satchel)
{
	int	x;
	int	y;

	x = satchel->vagabox;
	y = satchel->vagaboy;
	if (map[y][x] == '1' || x < 0 || x >= satchel->map_width
		|| y < 0 || y >= satchel->map_height || visited[y][x])
		return ;
	if (map[y][x] == 'C' || map[y][x] == 'E')
		satchel->path_found += 1;
	visited[y][x] = 1;
	satchel->vagabox = x + 1;
	satchel->vagaboy = y;
	depth_search(map, visited, satchel);
	satchel->vagabox = x - 1;
	satchel->vagaboy = y;
	depth_search(map, visited, satchel);
	satchel->vagabox = x;
	satchel->vagaboy = y + 1;
	depth_search(map, visited, satchel);
	satchel->vagabox = x;
	satchel->vagaboy = y - 1;
	depth_search(map, visited, satchel);
	satchel->vagabox = x;
	satchel->vagaboy = y;
}
