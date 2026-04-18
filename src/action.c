/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 10:46:29 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/25 07:00:22 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "solong.h"

void	movement(t_satchel *satchel)
{
	mlx_t *const	win = satchel->window;

	if (mlx_is_key_down(win, MLX_KEY_ESCAPE))
		mlx_close_window(win);
	if (mlx_is_key_down(win, MLX_KEY_DOWN) || mlx_is_key_down(win, MLX_KEY_S))
		move_down(satchel);
	if (mlx_is_key_down(win, MLX_KEY_UP) || mlx_is_key_down(win, MLX_KEY_W))
		move_up(satchel);
	if (mlx_is_key_down(win, MLX_KEY_RIGHT) || mlx_is_key_down(win, MLX_KEY_D))
		move_right(satchel);
	if (mlx_is_key_down(win, MLX_KEY_LEFT) || mlx_is_key_down(win, MLX_KEY_A))
		move_left(satchel);
	if (did_he_move(satchel))
		count_moves(satchel);
}

void	collect(t_satchel *satchel)
{
	const int	item[] = {3, 4, 5, 6};
	int			i;
	size_t		j;

	i = 0;
	while (i < 4)
	{
		j = 0;
		while (j < satchel->images[item[i]]->count)
		{
			if (satchel->images[item[i]]->instances[j].enabled
				&& did_it_hit((satchel->images[VAGABOND]->instances[0]),
					(satchel->images[item[i]]->instances[j]), 32))
			{
				satchel->images[item[i]]->instances[j].enabled = 0;
				satchel->collected_items += 1;
			}
			j++;
		}
		i++;
	}
}

bool	collected_all(t_satchel *satchel)
{
	if (satchel->total_items == satchel->collected_items)
	{
		return (true);
	}
	return (false);
}

void	count_moves(t_satchel *satchel)
{
	char	*number;

	number = NULL;
	if (satchel->countonscreen)
		mlx_delete_image(satchel->window, satchel->countonscreen);
	satchel->start_x = satchel->images[VAGABOND]->instances[0].x;
	satchel->start_y = satchel->images[VAGABOND]->instances[0].y;
	satchel->movecount += 1;
	number = ft_itoa(satchel->movecount);
	if (satchel->countstr)
	{
		free(satchel->countstr);
		satchel->countstr = NULL;
	}
	satchel->countstr = ft_strjoin(STEPSCOUNT, number);
	satchel->countonscreen = mlx_put_string(satchel->window,
			satchel->countstr, 10, 0);
	ft_printf(STEPSCOUNT "%d\n", satchel->movecount);
	free(number);
	number = NULL;
}
