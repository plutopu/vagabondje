/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_toupper.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/09 10:51:46 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/22 15:41:43 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/libft.h"

int	ft_toupper(int c)
{
	if (ft_isalpha(c) == 1)
	{
		if (c >= 'A' && c <= 'Z')
			return (c);
		else
			c = c - 32;
	}
	return (c);
}
