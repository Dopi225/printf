/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boadopo <boadopo@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 15:44:47 by boadopo           #+#    #+#             */
/*   Updated: 2026/11/05 15:44:47 by boadopo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(int c)
{
	unsigned char	ch;

	ch = (unsigned char)c;
	return (write(1, &ch, 1));
}

int	ft_putstr(char *s)
{
	int	i;

	i = 0;
	if (!s)
		return (write(1, "(null)", 6));
	while (s[i])
		i++;
	return (write(1, s, i));
}

int	ft_putnbr(int n)
{
	long	c;
	int		count;

	c = n;
	count = 0;
	if (c < 0)
	{
		count += ft_putchar('-');
		c = -c;
	}
	if (c > 9)
		count += ft_putnbr(c / 10);
	count += ft_putchar((c % 10) + '0');
	return (count);
}

int	ft_putnbr_base(unsigned long n, char *base)
{
	unsigned long	len;
	int				nb;

	len = 0;
	while (base[len])
		len++;
	nb = 0;
	if (n >= len)
		nb += ft_putnbr_base(n / len, base);
	nb += ft_putchar(base[n % len]);
	return (nb);
}

int	ft_putptr(void *ptr)
{
	int	count;

	if (!ptr)
		return (write(1, "(nil)", 5));
	count = write(1, "0x", 2);
	count += ft_putnbr_base((unsigned long)ptr, HEX_LOW);
	return (count);
}
