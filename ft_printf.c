/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boadopo <boadopo@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 15:48:07 by boadopo           #+#    #+#             */
/*   Updated: 2026/11/05 15:48:07 by boadopo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_converter(char s)
{
	char	*elmt;
	int		i;

	elmt = "cspdiuxX%";
	i = 0;
	while (elmt[i])
	{
		if (elmt[i] == s)
			return (1);
		i++;
	}
	return (0);
}

int	ft_conversion(char c, va_list *ap)
{
	if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(*ap, int)));
	else if (c == 'u')
		return (ft_putnbr_base(va_arg(*ap, unsigned int), DIGIT));
	else if (c == 'x')
		return (ft_putnbr_base(va_arg(*ap, unsigned int), HEX_LOW));
	else if (c == 'X')
		return (ft_putnbr_base(va_arg(*ap, unsigned int), HEX_UP));
	else if (c == 'c')
		return (ft_putchar(va_arg(*ap, int)));
	else if (c == 's')
		return (ft_putstr(va_arg(*ap, char *)));
	else if (c == 'p')
		return (ft_putptr(va_arg(*ap, void *)));
	else if (c == '%')
		return (write(1, "%", 1));
	return (0);
}

int	ft_invalid_end(const char *f)
{
	int	i;

	i = 0;
	while (f[i])
	{
		if (f[i] == '%')
		{
			if (!f[i + 1])
				return (1);
			i++;
		}
		i++;
	}
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		count;
	int		i;
	int		c;

	if (ft_invalid_end(format))
		return (-1);
	va_start(ap, format);
	count = 0;
	i = 0;
	while (format[i])
	{
		if (format[i] == '%' && ft_converter(format[i + 1]))
			c = ft_conversion(format[i + 1], &ap);
		else
			c = write(1, &format[i], 1);
		if (c < 0)
		{
			va_end(ap);
			return (-1);
		}
		count += c;
		i++;
	}
	va_end(ap);
	return (count);
}
