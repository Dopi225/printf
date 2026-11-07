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

int	ft_putnbr_base(unsigned long n, char *base)
{
	unsigned long	len;
	int				nb;
	int				c;

	len = 0;
	while (base[len])
		len++;
	nb = 0;
	if (n >= len)
	{
		nb += ft_putnbr_base(n / len, base);
		if (nb < 0)
			return (-1);
	}
	c = ft_putchar(base[n % len]);
	return (nb + c);
}

int	ft_putnbr(int n)
{
	int	c;
	int	count;

	count = 0;
	if (n >= 0)
		return (ft_putnbr_base(n, DIGIT));
	count = ft_putchar('-');
	if (count < 0)
		return (-1);
	c = ft_putnbr_base(-(long)n, DIGIT);
	if (c < 0)
		return (-1);
	return (count + c);
}

int	ft_putptr(void *ptr)
{
	int	count;
	int	c;

	if (!ptr)
		return (write(1, "(nil)", 5));
	count = write(1, "0x", 2);
	if (count < 0)
		return (-1);
	c = ft_putnbr_base((unsigned long)ptr, HEX_LOW);
	if (c < 0)
		return (-1);
	return (count + c);
}
