/* ************************************************************************** */
/*                                                                            */
/*                                                     #####        #####     */
/*   mapchecker.c                                      ######      ######     */
/*                                                     #######    #######     */
/*   By: mshulgin <mshulgin@student.codam.nl>          ### ####  #### ###     */
/*                                                     ###   ######   ###     */
/*   Created: 2025/07/18 19:22:58 by mshulgin          ###    ###     ###     */
/*   Updated: 2026/04/18 18:48:58 by mshulgin          ###            ###     */
/*                                                                            */
/* ************************************************************************** */

#include "solong.h"

bool	edges(char **map)
{
	size_t	width;
	int		height;
	size_t	i;
	size_t	length;

	width = line_length(map[0]);
	height = 0;
	i = 0;
	while (map[height])
	{
		length = line_length(map[height]);
		if (length != width)
			return (false);
		if (map[height][0] != '1' || (map[height][width - 1] != '1'))
			return (false);
		height++;
	}
	while (i < width && ((map[0][i] != '\n') || (map[height - 1][i])))
	{
		if ((map[0][i] != '1') || (map[height - 1][i] != '1'))
			return (false);
		i++;
	}
	return (true);
}

bool	too_small(char **map)
{
	size_t	width;
	int		height;

	height = 0;
	width = line_length(map[height]);
	while (map[height])
		height++;
	if (width < 3 || height < 3)
		return (true);
	return (false);
}

bool	too_big(char **map, t_satchel *satchel)
{
	int	w;
	int	h;

	window_size(map, satchel);
	mlx_get_monitor_size(0, &w, &h);
	if ((satchel->pixel_width > w)
		|| (satchel->pixel_height > h))
		return (true);
	return (false);
}

bool	map_size(char **map, t_satchel *satchel)
{
	if (too_small(map))
	{
		ft_printf(ERR MAPTOOSMALL);
		return (true);
	}
	else if (too_big(map, satchel))
	{
		ft_printf(ERR MAPTOOBIG);
		return (true);
	}
	return (false);
}

int	map_valid(char **map, t_satchel *satchel)
{
	if (map_size(map, satchel))
		return (0);
	else if (!edges(map))
	{
		ft_printf(ERR MAPEDGES);
		return (0);
	}
	else if (check_and_count_chars(map))
		satchel->total_items = count_anything(map, 'C');
	else
		return (0);
	return (1);
}
