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
	int	ret;

	i = 0;
	if (!s)
	{
		ret = write(1, "(null)", 6);
		return (ret);
	}
	while (s[i])
		i++;
	ret = write(1, s, i);
	return (ret);
}

int	ft_putnbr(int n)
{
	long	c;
	int		count;
	int		ret;

	c = n;
	count = 0;
	if (c < 0)
	{
		count += ft_putchar('-');
		c = -c;
	}
	if (c > 9)
		count += ft_putnbr(c / 10);
	ret = ft_putchar((c % 10) + '0');
	return (ret + count);
}

int	ft_putnbr_base(unsigned long n, char *base)
{
	unsigned long	len;
	int				nb;
	static int				ret;

	len = 0;
	while (base[len])
		len++;
	nb = 0;
	if (n >= len)
		nb += ft_putnbr_base(n / len, base);
	ret = ft_putchar(base[n % len]);
	return (ret + nb);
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
