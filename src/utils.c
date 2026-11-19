#include "malloc.h"

// arrondir size au multiple au dessus : align_up(42, 16) = 48, align_up(48, 16) = 48
size_t	align_up(size_t size, size_t multiple)
{
	return ((size + multiple - 1) / multiple * multiple);
}

// copier len octets de src vers dst (comme memcpy)
void	mem_copy(void *dst, const void *src, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		((char *)dst)[i] = ((const char *)src)[i];
		i++;
	}
}

// mettre len octets a 0 (comme bzero)
void	mem_zero(void *dst, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		((char *)dst)[i] = 0;
		i++;
	}
}

// print une string avec write (pas de printf parce que printf appelle malloc)
void	print_str(const char *str)
{
	size_t	len;

	len = 0;
	while (str[len] != '\0')	// on compte la taille
		len++;
	write(1, str, len);
}

// print un nombre en base 10 ou 16
void	print_number(size_t number, size_t base)
{
	if (number >= base)									// si ya plusieurs chiffre on print dabord ceux de gauche
		print_number(number / base, base);
	write(1, &"0123456789ABCDEF"[number % base], 1);	// puis le dernier chiffre
}
