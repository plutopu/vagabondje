/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 11:54:48 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/25 06:57:51 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "solong.h"

void	ft_hook(void *contents)
{
	t_satchel	*satchel;

	satchel = contents;
	movement(satchel);
	collect(satchel);
	if (did_it_hit_exit(satchel) && collected_all(satchel))
	{
		ft_printf(ENDGAME);
		mlx_close_window(satchel->window);
		return ;
	}
}

void	cleanup(char **map, t_satchel *satchel)
{
	int	i;

	i = 0;
	while (map[i])
	{
		free(map[i]);
		map[i] = NULL;
		i++;
	}
	free(map);
	map = NULL;
	mlx_terminate(satchel->window);
	exit(EXIT_FAILURE);
}

void	map_cleanup(t_satchel *satchel)
{
	delete_image(satchel);
	mlx_terminate(satchel->window);
	return ;
}

int	preliminary_checks(char **map, t_satchel *satchel)
{
	if (!map)
		return (map_cleanup(satchel), 1);
	if (!map_valid(map, satchel))
		return (cleanup(map, satchel), 1);
	if (!pathfinder(map, satchel))
		return (cleanup(map, satchel), 1);
	return (0);
}

int	main(int ac, char **av)
{
	t_satchel	satchel;
	char		**map;

	if (!correct_input(ac))
		return (1);
	satchel = (t_satchel){0};
	if (map_name(av[1]))
		exit(EXIT_FAILURE);
	satchel.window = window_init();
	img_processor(&satchel);
	map = load_map(av[1]);
	if (preliminary_checks(map, &satchel))
		return (1);
	handle_map(map, &satchel, OFFSET);
	window_size(map, &satchel);
	window_setup(&satchel);
	mlx_loop_hook(satchel.window, ft_hook, &satchel);
	mlx_loop(satchel.window);
	mlx_close_window(satchel.window);
	delete_image(&satchel);
	cleanup(map, &satchel);
	exit(EXIT_SUCCESS);
}
