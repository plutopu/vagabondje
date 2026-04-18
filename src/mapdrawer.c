/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mapdrawer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 21:18:02 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/25 07:13:13 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "solong.h"

void	notice_vagabond(t_satchel *satchel, int y)
{
	satchel->vagabox = satchel->x;
	satchel->vagaboy = y;
}

void	put_stuff_on_the_map(int i, int y, t_satchel *satchel, char **map)
{
	int	j;

	j = -1;
	while (++j < satchel->map_width)
	{
		if (map[i][j] == '1')
			draw_woodland(satchel, y, '1');
		else if (map[i][j] == 'P')
		{
			notice_vagabond(satchel, y);
			draw_woodland(satchel, y, '0');
		}
		else if (map[i][j] == 'C')
			draw_items(satchel);
		else if (map[i][j] == '0')
			draw_woodland(satchel, y, '0');
		else if (map[i][j] == 'E')
			draw_woodland(satchel, y, 'E');
		satchel->x += PPI;
	}
}

void	handle_map(char **map, t_satchel *satchel, int y)
{
	int			i;

	i = 0;
	satchel->x = 0;
	satchel->y = y;
	satchel->map_width = ft_strlen(map[i]);
	put_stuff_on_the_map(i, y, satchel, map);
	if (map[i + 1])
		handle_map(&map[i + 1], satchel, satchel->y + PPI);
	else
	{
		mlx_image_to_window(satchel->window, satchel->images[VAGABOND],
			satchel->vagabox, satchel->vagaboy);
		satchel->start_x = satchel->images[VAGABOND]->instances[0].x;
		satchel->start_y = satchel->images[VAGABOND]->instances[0].y;
	}
}

void	draw_items(t_satchel *satchel)
{
	const int	item[] = {3, 4, 5, 6};
	static int	i = 0;

	satchel->collected_items = 0;
	mlx_image_to_window(satchel->window, satchel->images[PATH],
		satchel->x, satchel->y);
	mlx_image_to_window(satchel->window, satchel->images[item[i % 4]],
		satchel->x, satchel->y);
	i++;
}

void	draw_woodland(t_satchel *satchel, int y, char c)
{
	if (c == '1')
	{
		mlx_image_to_window(satchel->window, satchel->images[PATH],
			satchel->x, satchel->y);
		mlx_image_to_window(satchel->window, satchel->images[TREE],
			satchel->x, y);
	}
	else if (c == '0')
		mlx_image_to_window(satchel->window, satchel->images[PATH],
			satchel->x, y);
	else if (c == 'E')
	{
		mlx_image_to_window(satchel->window, satchel->images[PATH],
			satchel->x, satchel->y);
		mlx_image_to_window(satchel->window, satchel->images[EXIT],
			satchel->x, y);
	}
}
