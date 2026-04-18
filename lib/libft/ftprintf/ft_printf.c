/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshulgin <mshulgin@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 13:38:47 by mshulgin          #+#    #+#             */
/*   Updated: 2025/07/25 06:41:03 by mshulgin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"

// Checks the specifier and calls an appropriate function
int	handle_conversion(const char specifier, va_list args)
{
	if (specifier == 'c')
		return (print_char(va_arg(args, int)));
	if (specifier == 's')
		return (print_string(va_arg(args, char *)));
	if (specifier == 'p')
		return (print_ptr(va_arg(args, void *)));
	if (specifier == 'd' || specifier == 'i')
		return (print_num(va_arg(args, int)));
	if (specifier == 'u')
		return (print_unsigned(va_arg(args, unsigned int)));
	if (specifier == 'x')
		return (print_hex(va_arg(args, unsigned int), 0));
	if (specifier == 'X')
		return (print_hex(va_arg(args, unsigned int), 1));
	if (specifier == '%')
		return (print_char('%'));
	return (0);
}

// Handles variadic arguments
// Looks for % and calls conversion,
// otherwise prints the string as it is
int	ft_printf(const char *format, ...)
{
	va_list	args;
	size_t	count;

	count = 0;
	va_start(args, format);
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			if (*format == '\0')
				break ;
			count = count + handle_conversion(*format, args);
		}
		else
			count = count + print_char(*format);
		format++;
	}
	va_end(args);
	return (count);
}
