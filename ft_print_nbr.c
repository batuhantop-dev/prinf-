/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_nbr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: btop <btop@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 19:01:15 by btop              #+#    #+#             */
/*   Updated: 2026/05/14 19:01:19 by btop             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

//işaretli tam sayıları (%d veya %i) yazdırır
int ft_print_nbr(int n)
{
	long num;
	int count;
	count = 0;
	num = n; // int türündeki n'yi long türüne atayarak genişletiyoruz,
	//böylece negatif sayıları doğru şekilde işleyebiliriz

	if (num < 0)
	{
		count += ft_print_char('-');
		num = -num;
	}
	if (num >= 10)
		count += ft_print_nbr(num / 10);
	count += ft_print_char((num % 10) + '0');
	return (count);
}

// İşaretsiz tam sayıları (%u) yazdırır ve uzunluğunu döndürür.
int	ft_print_unsigned(unsigned int n)
{
	int	count;

	count = 0;
	if (n > 9)
		count += ft_print_unsigned(n / 10);
	count += ft_print_char((n % 10) + '0');
	return (count);
}
