//
// Created by Batuhan on 12.05.2026.
//
#include "ft_printf.h"

int ft_print_char(int c)
{
	write(1, &c, 1);
	return (1);
}

//yüzde işaretini yazdırır ve 1 döndürür çünkü sadece bir karakter yazdırılır
int ft_print_percent(void)
{
	write(1, "%", 1);
	return (1);
}

// bir stringi karrakter karekter yazdırır ve toplam uzunluğu döndürür
int ft_print_str(char *str)
{
	int count;
	count = 0;
	// orijinal printf, NULL bir string geldiğinde "(null)" yazdırır
	if (str == NULL)
	{
		write(1, "(null)", 6);
		return (0);
	}
	while (str[count] != '\0')
	{
		write(1, &str[count], 1);
		count++;
	}
	return (count);
}