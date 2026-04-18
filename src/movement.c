/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 10:46:34 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/22 13:34:33 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "solong.h"

void	move_down(t_satchel *satchel)
{
	satchel->images[VAGABOND]->instances[0].y += STEP;
	if (did_it_hit_wall(satchel))
		move_up(satchel);
}

void	move_up(t_satchel *satchel)
{
	satchel->images[VAGABOND]->instances[0].y -= STEP;
	if (did_it_hit_wall(satchel))
		move_down(satchel);
}

void	move_right(t_satchel *satchel)
{
	satchel->images[VAGABOND]->instances[0].x += STEP;
	if (did_it_hit_wall(satchel))
		move_left(satchel);
}

void	move_left(t_satchel *satchel)
{
	satchel->images[VAGABOND]->instances[0].x -= STEP;
	if (did_it_hit_wall(satchel))
		move_right(satchel);
}
