//
// Created by Batuhan on 12.05.2026.
//

#include "ft_printf.h"

// İşaretsiz bir tam sayıyı 16'lık tabanda yazdırır.
int	ft_print_hex(unsigned int n, char format)
{
	int		count;
	char	*base;

	count = 0;
	if (format == 'x')
		base = "0123456789abcdef"; // Küçük harf formatı
	else
		base = "0123456789ABCDEF"; // Büyük harf formatı

	if (n >= 16)
		count += ft_print_hex(n / 16, format); // Recursion
	count += ft_print_char(base[n % 16]);      // Mod alarak string'den harfi seç

	return (count);
}

