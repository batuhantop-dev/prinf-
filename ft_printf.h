/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: btop <btop@student.42istanbul.com.tr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 19:01:32 by btop              #+#    #+#             */
/*   Updated: 2026/05/14 19:01:35 by btop             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef FT_PRINTF_FT_PRINTF_H
#define FT_PRINTF_FT_PRINTF_H

#include <stdarg.h>
#include <unistd.h>

int		ft_printf(const char *format, ...);
int		ft_check_format(va_list args, const char format);
int		ft_print_char(int c); // char türündeki bir argümanı çekerken, va_arg(args, int) kullanılır çünkü char türü, varargs fonksiyonlarında int olarak genişletilir (promote edilir). Bu, C dilinde varargs fonksiyonlarında yaygın bir durumdur. Bu nedenle, char türündeki bir argümanı çekerken, va_arg(args, int) kullanılır.
int		ft_print_str(char *str); // NULL bir string geldiğinde "(null)" yazdırır
int		ft_print_percent(void); // % işaretini yazdırır
int		ft_print_nbr(int n); // işaretli tam sayıları (%d veya %i) yazdırır
int		ft_print_unsigned(unsigned int n); // İşaretsiz tam sayıları (%u) yazdırır ve uzunluğunu döndürür.
int	ft_print_hex(unsigned int n, char format);
int	ft_print_ptr(unsigned long ptr);
int	ft_print_ptr_hex(unsigned long n); //c dosyasında static de yapabilirsin.

#endif //FT_PRINTF_FT_PRINTF_H
