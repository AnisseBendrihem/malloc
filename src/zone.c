#include "malloc.h"

// return le type de zone qui va avec la taille
t_type	get_type(size_t size)
{
	if (size <= TINY_MAX)		// de 1 a 128
		return (TINY);
	if (size <= SMALL_MAX)		// de 129 a 1024
		return (SMALL);
	return (LARGE);				// au dessus
}

// calculer la taille quon va demander a mmap pour une zone
static size_t	zone_size(t_type type, size_t size)
{
	size_t	total;

	total = sizeof(t_zone);										// len-tete de la zone
	if (type == TINY)
		total += MIN_ALLOCS * (sizeof(t_block) + TINY_MAX);		// 100 blocs de 128 + leur en-tete = 16032
	else if (type == SMALL)
		total += MIN_ALLOCS * (sizeof(t_block) + SMALL_MAX);	// 100 blocs de 1024 + leur en-tete = 105632
	else
		total += sizeof(t_block) + size;						// LARGE : juste le bloc demander
	return (align_up(total, (size_t)sysconf(_SC_PAGESIZE)));	// on arrondi a la page : TINY = 16384, SMALL = 106496
}

// ranger la zone dans la liste globale, trier par adresse (pour show_alloc_mem)
static void	zone_insert(t_zone *zone)
{
	t_zone	*prev;

	if (g_heap.zones == NULL || zone < g_heap.zones)				// liste vide ou zone avant la premiere : elle passe en premier
	{
		zone->next = g_heap.zones;
		g_heap.zones = zone;
		return ;
	}
	prev = g_heap.zones;
	while (prev->next != NULL && prev->next < zone)		// on avance tant que la suivante a une adresse plus petite
		prev = prev->next;
	zone->next = prev->next;							// on met la zone entre prev et la suivante
	prev->next = zone;
}

// demander une nouvelle zone au systeme
// au debut ca donne : [ t_zone | t_block |        un seul gros bloc libre        ]
t_zone	*zone_new(t_type type, size_t size)
{
	t_zone	*zone;
	size_t	total;

	total = zone_size(type, size);
	zone = mmap(NULL, total, PROT_READ | PROT_WRITE,	// NULL = le systeme choisi ladresse, on peut lire et ecrire dedans
			MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);		// que pour mon processus, et cest pas un fichier juste de la memoire
	if (zone == MAP_FAILED)								// protection en cas dechec de mmap
		return (NULL);
	zone->type = type;
	zone->size = total;
	zone->blocks = (t_block *)(zone + 1);				// le premier bloc est juste apres len-tete de la zone
	zone->blocks->size = total - sizeof(t_zone) - sizeof(t_block);	// il prend toute la place qui reste
	zone->blocks->asked = 0;
	zone->blocks->free = 1;								// il est libre
	zone->blocks->next = NULL;							// et cest le seul
	zone_insert(zone);									// on ajoute la zone a la liste
	return (zone);
}

// enlever la zone de la liste et la rendre au systeme
void	zone_remove(t_zone *zone)
{
	t_zone	*prev;

	if (g_heap.zones == zone)				// si cest la premiere de la liste
		g_heap.zones = zone->next;
	else
	{
		prev = g_heap.zones;
		while (prev->next != zone)		// on cherche la zone juste avant
			prev = prev->next;
		prev->next = zone->next;		// on saute la zone a degager
	}
	munmap(zone, zone->size);			// on rend la memoire au systeme
}
