/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boadopo <boadopo@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 15:44:51 by boadopo           #+#    #+#             */
/*   Updated: 2026/11/05 15:44:51 by boadopo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H
# define HEX_LOW "0123456789abcdef"
# define HEX_UP "0123456789ABCDEF"
# define DIGIT "0123456789"
# include <stdarg.h>
# include <unistd.h>

int	ft_putchar(int c);
int	ft_putstr(char *s);
int	ft_putnbr(int n);
int	ft_putnbr_base(unsigned long n, char *base);
int	ft_putptr(void *ptr);
int	ft_converter(char s);
int	ft_conversion(char c, va_list *ap);
int	ft_invalid_end(const char *f);
int	ft_printf(const char *format, ...);
#endif
