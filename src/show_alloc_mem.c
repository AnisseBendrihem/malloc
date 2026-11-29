#include "malloc.h"

// print un bloc : 0xA0020 - 0xA004A : 42 bytes
static void	show_block(t_block *block)
{
	print_address(block + 1);							// le debut des donnees (juste apres len-tete)
	ft_putstr_fd(" - ", 1);
	print_address((char *)(block + 1) + block->asked);	// la fin = le debut + la taille demander
	ft_putstr_fd(" : ", 1);
	print_number(block->asked, 10);						// la taille demander par le user
	ft_putstr_fd(" bytes\n", 1);
}

// print une zone et ses blocs utiliser, return le nombre doctets utiliser dans la zone
static size_t	show_zone(t_zone *zone)
{
	t_block	*block;
	size_t	total;

	print_zone(zone);					// le type de la zone et son adresse
	ft_putstr_fd("\n", 1);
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
	zone = g_heap.zones;
	while (zone != NULL)				// les zones sont deja trier par adresse donc on a juste a parcourir
	{
		total += show_zone(zone);
		zone = zone->next;
	}
	ft_putstr_fd("Total : ", 1);
	print_number(total, 10);
	ft_putstr_fd(" bytes\n", 1);
	pthread_mutex_unlock(&g_lock);		// on le rend
}

// bonus : appeler tout seul a la fin du programme, si MALLOC_LEAKS=1 on print ce qui a jamais ete free
__attribute__((destructor))
static void	show_leaks_at_exit(void)
{
	if (!g_heap.leaks)
		return ;
	ft_putstr_fd("--- MALLOC_LEAKS : still allocated at exit ---\n", 1);
	show_alloc_mem();
}
