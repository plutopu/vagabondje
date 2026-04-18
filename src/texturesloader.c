/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texturesloader.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 17:37:36 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/24 18:43:34 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "solong.h"

mlx_texture_t	*textures(const char *filename)
{
	mlx_texture_t	*temp_texture;

	temp_texture = mlx_load_png(filename);
	return (temp_texture);
}

void	img_processor(t_satchel *satchel)
{
	int				i;
	mlx_image_t		*temp_image;
	mlx_texture_t	*temp_texture;
	const char		*array_of_names[] = {"textures/wall.png",	\
		"textures/path.png", "textures/exit.png", "textures/boot.png",	\
		"textures/hammer.png", "textures/sword.png", "textures/bow.png",	\
		"textures/Vagabond.png"};

	i = 0;
	while (i < 8)
	{
		temp_texture = textures(array_of_names[i]);
		temp_image = mlx_texture_to_image(satchel->window, temp_texture);
		satchel->images[i] = temp_image;
		mlx_delete_texture(temp_texture);
		i++;
	}
}
