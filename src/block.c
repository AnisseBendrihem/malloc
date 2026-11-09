#include "malloc.h"

// chercher le premier bloc libre assez grand dans les zones du bon type (first fit)
t_block	*block_find_free(t_type type, size_t size)
{
	t_zone	*zone;
	t_block	*block;

	zone = g_zones;
	while (zone != NULL)							// on parcour toute les zones
	{
		block = NULL;
		if (zone->type == type)						// on regarde que les zones du bon type
			block = zone->blocks;
		while (block != NULL)						// on parcour tout les blocs de la zone
		{
			if (block->free && block->size >= size)	// libre et assez grand : cest bon
				return (block);
			block = block->next;
		}
		zone = zone->next;
	}
	return (NULL);									// ya aucun bloc libre assez grand
}
