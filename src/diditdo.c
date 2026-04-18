/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   diditdo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 10:49:20 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/22 13:34:13 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "solong.h"

bool	did_it_hit(mlx_instance_t instance_1, mlx_instance_t instance_2, int d)
{
	if (((instance_1.x < instance_2.x + d) && (instance_1.x > instance_2.x - d))
		&& ((instance_1.y < instance_2.y + d)
			&& (instance_1.y > instance_2.y - d)))
	{
		return (true);
	}
	return (false);
}

bool	did_it_hit_wall(t_satchel *satchel)
{
	size_t	i;

	i = 0;
	while (i < satchel->images[TREE]->count)
	{
		if (did_it_hit((satchel->images[VAGABOND]->instances[0]),
				(satchel->images[TREE]->instances[i]), SQUEEZE))
		{
			return (true);
		}
		i++;
	}
	return (false);
}

bool	did_it_hit_exit(t_satchel *satchel)
{
	if (did_it_hit((satchel->images[VAGABOND]->instances[0]),
			(satchel->images[EXIT]->instances[0]), 32))
	{
		return (true);
	}
	return (false);
}

bool	did_he_move(t_satchel *satchel)
{
	if (abs(satchel->images[VAGABOND]->instances[0].x - satchel->start_x) >= PPI
		|| abs(satchel->images[VAGABOND]->instances[0].y
			- satchel->start_y) >= PPI)
		return (true);
	return (false);
}
