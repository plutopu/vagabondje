/* ************************************************************************** */
/*                                                                            */
/*                                                     #####        #####     */
/*   windowhandler.c                                   ######      ######     */
/*                                                     #######    #######     */
/*   By: mshulgin <mshulgin@student.codam.nl>          ### ####  #### ###     */
/*                                                     ###   ######   ###     */
/*   Created: 2025/07/14 16:31:58 by mshulgin          ###    ###     ###     */
/*   Updated: 2026/04/18 19:25:49 by mshulgin          ###            ###     */
/*                                                                            */
/* ************************************************************************** */

#include "solong.h"

void	ft_error(void)
{
	fprintf(stderr, "%s", mlx_strerror(mlx_errno));
	exit(EXIT_FAILURE);
}

mlx_t	*window_init(void)
{
	mlx_t	*window;

	window = mlx_init(100, 100, "Vagabondje", true);
	if (!window)
		ft_error();
	return (window);
}

void	delete_image(t_satchel *satchel)
{
	int	i;

	i = 0;
	while (i < 8)
	{
		mlx_delete_image(satchel->window, satchel->images[i]);
		i++;
	}
	mlx_delete_image(satchel->window, satchel->countonscreen);
	free(satchel->countstr);
	satchel->countstr = NULL;
}

void	window_size(char **map, t_satchel *satchel)
{
	int32_t	width;
	int32_t	height;

	height = 0;
	width = line_length(map[height]);
	while (map[height])
		height++;
	satchel->pixel_width = width * PPI;
	satchel->pixel_height = height * PPI;
}

void	window_setup(t_satchel *satchel)
{
	int	w;
	int	h;

	mlx_get_monitor_size(0, &w, &h);
	mlx_set_window_size(satchel->window, satchel->pixel_width,
		satchel->pixel_height + OFFSET);
	mlx_set_window_pos(satchel->window, 
		w / 2 - (satchel->pixel_width / 2), 
		h / 2 - ((satchel->pixel_height + OFFSET) / 2));
}
