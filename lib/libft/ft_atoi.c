/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/16 16:07:36 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/22 15:51:04 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>
#include <unistd.h>
#include <stdlib.h>

static const char	*spaces(const char *nptr)
{
	while (*nptr == ' ' || (*nptr >= '\t' && *nptr <= '\r'))
		nptr++;
	return (nptr);
}

static int	sign(const char **nptr)
{
	int	minus;
	int	signs_flag;

	minus = 1;
	signs_flag = 0;
	while (**nptr == '-' || **nptr == '+')
	{
		if (signs_flag)
			return (0);
		if (**nptr == '-')
		{
			minus = -minus;
		}
		signs_flag = 1;
		(*nptr)++;
	}
	return (minus);
}

int	ft_atoi(const char *nptr)
{
	long	result;
	int		sign_val;
	int		i;

	result = 0;
	i = 0;
	nptr = spaces(nptr);
	sign_val = sign(&nptr);
	while (nptr[i] && nptr[i] >= '0' && nptr[i] <= '9')
	{
		if (i > 9)
		{
			write(1, "INT overflow\n", 14);
			exit (1);
		}
		result = result * 10 + (nptr[i] - '0');
		i++;
	}
	result *= sign_val;
	if (result < INT_MIN || result > INT_MAX)
	{
		write(1, "INT overflow\n", 14);
		exit (1);
	}
	return (result);
}
