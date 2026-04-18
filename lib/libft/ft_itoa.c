/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 13:19:18 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/22 16:59:54 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/libft.h"

static char	*handle_zero(void)
{
	char	*str;

	str = malloc(2);
	if (!str)
		return (NULL);
	if (str)
	{
		str[0] = '0';
		str[1] = '\0';
	}
	return (str);
}

static unsigned int	get_num(int n, int *len)
{
	unsigned int	num;

	if (n < 0)
	{
		num = (unsigned int)(-n);
		(*len)++;
	}
	else
	{
		num = (unsigned int)n;
	}
	return (num);
}

static int	calc_len(unsigned int num)
{
	int	len;

	len = 0;
	while (num > 0)
	{
		num = num / 10;
		len++;
	}
	return (len);
}

char	*ft_itoa(int n)
{
	unsigned int	num;
	char			*str;
	int				len;

	len = 0;
	if (n == 0)
		return (handle_zero());
	num = get_num(n, &len);
	len = len + calc_len(num);
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	str[len] = '\0';
	while (num > 0)
	{
		str[--len] = (num % 10) + '0';
		num = num / 10;
	}
	if (n < 0)
		str[0] = '-';
	return (str);
}
