/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tolower.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/09 13:58:03 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/22 15:41:49 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/libft.h"

int	ft_tolower(int c)
{
	if (ft_isalpha(c) == 1)
	{
		if (c >= 'a' && c <= 'z')
			return (c);
		else
			c = c + 32;
	}
	return (c);
}
