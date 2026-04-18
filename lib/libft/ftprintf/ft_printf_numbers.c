/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_numbers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 11:30:14 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/25 06:39:37 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"

// Prints integers. Recursive in case of bigger numbers,
// handles min int via casting to unsigned
int	print_num(int n)
{
	size_t			count;
	unsigned int	num;

	count = 0;
	if (n < 0)
	{
		count = count + print_char('-');
		num = (unsigned int)(-n);
	}
	else
		num = (unsigned int)n;
	if (num >= 10)
		count = count + print_num(num / 10);
	count = count + print_char((num % 10) + '0');
	return (count);
}

// Prints unsigned integers. Also recursive
int	print_unsigned(unsigned int n)
{
	size_t	count;

	count = 0;
	if (n >= 10)
		count = count + print_unsigned(n / 10);
	count = count + print_char((n % 10) + '0');
	return (count);
}

// Prints hexadecimals. Same principle
int	print_hex(unsigned long long n, int uppercase)
{
	size_t	count;

	count = 0;
	if (n >= 16)
		count = count + print_hex(n / 16, uppercase);
	if (uppercase)
		count = count + print_char("0123456789ABCDEF"[n % 16]);
	else
		count = count + print_char("0123456789abcdef"[n % 16]);
	return (count);
}
