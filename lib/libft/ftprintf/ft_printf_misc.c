/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_misc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 11:40:08 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/25 06:40:52 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"

// Prints characters (duh)
int	print_char(char c)
{
	return (write(1, &c, 1));
}

// Prints pointer address, uses print_hex
// Checks for null pointer
int	print_ptr(void *ptr)
{
	unsigned long long	address;
	size_t				count;

	address = (unsigned long long)ptr;
	count = 0;
	if (ptr == 0)
		count = count + print_string("(nil)");
	else
	{
		count = count + print_string("0x");
		count = count + print_hex(address, 0);
	}
	return (count);
}

// Prints a string char by char via print_char
// Checks for null input
int	print_string(char *s)
{
	size_t	count;

	count = 0;
	if (!s)
		return (print_string("(null)"));
	while (*s)
		count = count + print_char(*s++);
	return (count);
}
