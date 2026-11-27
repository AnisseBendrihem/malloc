#include "malloc.h"

// arrondir size au multiple au dessus : align_up(42, 16) = 48, align_up(48, 16) = 48
size_t	align_up(size_t size, size_t multiple)
{
	return ((size + multiple - 1) / multiple * multiple);
}

// print un nombre en base 10 ou 16 (ft_putnbr_fd prend un int, trop petit pour une taille ou une adresse)
void	print_number(size_t number, size_t base)
{
	if (number >= base)									// si ya plusieurs chiffre on print dabord ceux de gauche
		print_number(number / base, base);
	write(1, &"0123456789ABCDEF"[number % base], 1);	// puis le dernier chiffre
}

// print une adresse en hexa : 0xA0000
void	print_address(void *address)
{
	ft_putstr_fd("0x", 1);
	print_number((size_t)address, 16);
}

// print le type dune zone et son adresse : TINY : 0xA0000
void	print_zone(t_zone *zone)
{
	if (zone->type == TINY)
		ft_putstr_fd("TINY : ", 1);
	else if (zone->type == SMALL)
		ft_putstr_fd("SMALL : ", 1);
	else
		ft_putstr_fd("LARGE : ", 1);
	print_address(zone);
}
