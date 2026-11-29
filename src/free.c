#include "malloc.h"

// return 1 si cest la seul zone de son type
static int	is_only_zone_of_type(t_zone *zone)
{
	t_zone	*other;

	other = g_heap.zones;
	while (other != NULL)									// on parcour toute les zones
	{
		if (other != zone && other->type == zone->type)		// ya une autre zone du meme type
			return (0);
		other = other->next;
	}
	return (1);
}

// return 1 si ya plus aucun malloc dans la zone
static int	zone_is_empty(t_zone *zone)
{
	return (zone->blocks->free && zone->blocks->next == NULL);	// il reste un seul bloc et il est libre
}

// le vrai free, sans le verrou
void	free_unlocked(void *ptr)
{
	t_zone	*zone;
	t_block	*block;

	block = block_find(ptr, &zone);		// on retrouve le bloc qui va avec ptr
	if (block == NULL)					// pointeur inconnu ou deja free : on fait rien, pas de crash
		return ;
	debug_free(ptr, block->asked);		// bonus : les options de debug (log et scribble)
	block->free = 1;					// on dit que le bloc est libre
	block_merge(zone);					// on recolle les blocs libre qui sont a cote (defragmentation)
	if (!zone_is_empty(zone))			// il reste des malloc dans la zone donc on la garde
		return ;
	if (zone->type == LARGE || !is_only_zone_of_type(zone))	// on garde toujours une zone TINY et une SMALL davance
		zone_remove(zone);				// la zone est vide : on la rend au systeme (munmap)
}

void	free(void *ptr)
{
	if (ptr == NULL)					// free(NULL) fait rien
		return ;
	pthread_mutex_lock(&g_lock);		// on prend le verrou, un seul thread a la fois
	free_unlocked(ptr);
	pthread_mutex_unlock(&g_lock);		// on le rend
}
