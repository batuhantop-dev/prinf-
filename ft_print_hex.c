/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: btop <btop@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 16:10:52 by btop              #+#    #+#             */
/*   Updated: 2026/05/14 19:52:06 by btop             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

// İşaretsiz bir tam sayıyı 16'lık tabanda yazdırır.
// unsigned int de ilk bit işareti tutmayacağı için daha büyük sayıları tutabilir 2 katı
int	ft_print_hex(unsigned int n, char format)
{
	int		count;
	char	*base;

	count = 0;
	if (format == 'x')
		base = "0123456789abcdef";
	else
		base = "0123456789ABCDEF";

	if (n >= 16)
		count += ft_print_hex(n / 16, format); // Recursion
	count += ft_print_char(base[n % 16]);      // Mod alarak string'den harfi seç

	return (count);
}

int	ft_print_ptr_hex(unsigned long n)
{
	int		count;
	char	*base;

	count = 0;
	base = "0123456789abcdef";
	if (n >= 16)
		count += ft_print_ptr_hex(n / 16);
	count += ft_print_char(base[n % 16]);
	return (count);
}

int	ft_print_ptr(unsigned long ptr)
{
	int	count;

	count = 0;
	// Önemli: Eğer pointer NULL (0) ise Mac ortamlarında genellikle "0x0" basılır.
	if (!ptr)
		return (ft_print_str("(nil)"));

	count += ft_print_str("0x");          // Başlangıca 0x ekle
	count += ft_print_ptr_hex(ptr);       // Adresi yazdır
	return (count);
}
