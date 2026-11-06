/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_conversion.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boadopo <boadopo@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 15:04:08 by boadopo           #+#    #+#             */
/*   Updated: 2026/11/05 15:04:08 by boadopo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(char c)
{
	write(1, &c, 1);
	return (1);
}

int	ft_putstr(char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		write(1, &s[i], 1);
		i++;
	}
	return (1);
}

int	ft_putnbr(int n)
{
	long	c;

	c = n;
	if (c < 0)
	{
		write(1, '-', 1);
		c = -c;
	}
	if (c > 9)
		ft_putnbr(c / 10);
	ft_putchar((c % 10) + '0');
	return (1);
}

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

int	ft_conversion(char c, va_list ap)
{
	if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(ap, int)));
	else if (c == 'u')
		return (ft_putnbr_base(va_arg(ap, unsigned int), DIGIT));
	else if (c == 'x' || c == 'X')
			return (ft_putnbr_base(va_arg(ap, unsigned int), HEX_LOW));
	else if (c == 'X')
		return (ft_putnbr_base(va_arg(ap, unsigned int), HEX_UP));
	else if (c == 'c')
		return (ft_putchar(va_arg(ap, char)));
	else if (c == 's')
		return (ft_putstr(va_arg(ap, char *)));
	else if (c == 'p')
		return (ft_putptr(va_arg(ap, void *)));
	else if (c == '%')
		return (write(1, "%", 1));
	return (0);
}
