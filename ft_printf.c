/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: btop <btop@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 19:00:50 by btop              #+#    #+#             */
/*   Updated: 2026/05/14 21:21:04 by btop             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_check_format(va_list args, const char format)
{
	int	print_length;

	print_length = 0;
	if (format == 'c')
		print_length += ft_print_char(va_arg(args, int));// neden int çünkü char türü,
		// va_arg ile çekilirken int olarak genişletilir (promote edilir). Bu, C dilinde varargs fonksiyonlarında yaygın bir durumdur. Bu nedenle, char türündeki bir argümanı çekerken, va_arg(args, int) kullanılır.
	else if (format == 's')
		print_length += ft_print_str(va_arg(args, char *));
	else if (format == 'p')
		print_length += ft_print_ptr(va_arg(args, unsigned long));
	else if (format == 'd' || format == 'i')
		print_length += ft_print_nbr(va_arg(args, int));
	else if (format == 'u')
		print_length += ft_print_unsigned(va_arg(args, unsigned int));
	else if (format == 'x' || format == 'X')
		print_length += ft_print_hex(va_arg(args, unsigned int), format);
	else if (format == '%')
		print_length += ft_print_percent();
	return (print_length);
}

int		ft_printf(const char *format, ...)
{
	va_list args;
	int		i;
	int		print_lenght;

	i = 0;
	print_lenght = 0;
	va_start(args, format);
	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			i++; // % den sonraki karaktere geç asıl formata gel
			// burda çantadan veri çekip yönlendirme yapacağız
			// örneğin %d gördük diyelim, args içinden bir int çekip ft_putnbr ile yazdıracağız
			 print_lenght += ft_check_format(args, format[i]);
			// bu fonksiyon format[i] e göre args içinden veri çekip yazdıracak ve yazdırılan karakter sayısını döndürecek
		}
		else
		{
			// onormal bir karakter, direkt ekrana yazdır ve sayacı artır
			 print_lenght += ft_print_char(format[i]);
		}
		i++;
	}
	va_end(args);
	return (print_lenght);
}
