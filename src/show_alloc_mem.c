#include "malloc.h"

// print une adresse en hexa : 0xA0000
static void	print_address(void *address)
{
	print_str("0x");
	print_number((size_t)address, 16);
}

// print un bloc : 0xA0020 - 0xA004A : 42 bytes
static void	show_block(t_block *block)
{
	print_address(block + 1);							// le debut des donnees (juste apres len-tete)
	print_str(" - ");
	print_address((char *)(block + 1) + block->asked);	// la fin = le debut + la taille demander
	print_str(" : ");
	print_number(block->asked, 10);						// la taille demander par le user
	print_str(" bytes\n");
}

// print une zone et ses blocs utiliser, return le nombre doctets utiliser dans la zone
static size_t	show_zone(t_zone *zone)
{
	t_block	*block;
	size_t	total;

	if (zone->type == TINY)				// on print le type de la zone
		print_str("TINY : ");
	else if (zone->type == SMALL)
		print_str("SMALL : ");
	else
		print_str("LARGE : ");
	print_address(zone);				// et son adresse
	print_str("\n");
	total = 0;
	block = zone->blocks;
	while (block != NULL)				// on parcour tout les blocs de la zone
	{
		if (!block->free)				// on print que les blocs utiliser
		{
			show_block(block);
			total += block->asked;		// on compte les octets
		}
		block = block->next;
	}
	return (total);
}

void	show_alloc_mem(void)
{
	t_zone	*zone;
	size_t	total;

	pthread_mutex_lock(&g_lock);		// on prend le verrou pour que personne touche aux zones pendant quon print
	total = 0;
	zone = g_zones;
	while (zone != NULL)				// les zones sont deja trier par adresse donc on a juste a parcourir
	{
		total += show_zone(zone);
		zone = zone->next;
	}
	print_str("Total : ");
	print_number(total, 10);
	print_str(" bytes\n");
	pthread_mutex_unlock(&g_lock);		// on le rend
}
