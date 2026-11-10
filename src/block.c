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

// couper un bloc en 2 : on garde size octets et le reste devient un nouveau bloc libre
// avant : [ en-tete |            bloc trop grand              ]
// apres : [ en-tete |   size   ][ en-tete |   reste (libre)   ]
void	block_split(t_block *block, size_t size)
{
	t_block	*rest;

	if (block->size < size + sizeof(t_block) + ALIGNMENT)	// le reste est trop petit pour un en-tete + 16 octets, on coupe pas
		return ;
	rest = (t_block *)((char *)(block + 1) + size);		// le nouveau bloc commence juste apres nos size octets
	rest->size = block->size - size - sizeof(t_block);	// ce quil reste moins son en-tete
	rest->asked = 0;
	rest->free = 1;										// il est libre
	rest->next = block->next;							// on le met entre block et le suivant
	block->size = size;
	block->next = rest;
}
