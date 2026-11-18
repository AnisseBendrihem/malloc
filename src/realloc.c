#include "malloc.h"

// essayer de faire rentrer size octets dans le bloc sans le bouger, return 1 si ca marche
static int	resize_in_place(t_zone *zone, t_block *block, size_t size)
{
	t_block	*next;

	if (block->size >= size)				// le bloc est deja assez grand, ya rien a faire
		return (1);
	next = block->next;
	if (get_type(size) != zone->type)		// la nouvelle taille change de type (genre TINY -> SMALL)
		return (0);
	if (next == NULL || !next->free)		// ya pas de bloc libre juste apres
		return (0);
	if (block->size + sizeof(t_block) + next->size < size)	// meme les 2 blocs coller cest trop petit
		return (0);
	block->size += sizeof(t_block) + next->size;	// on mange le bloc dapres et son en-tete
	block->next = next->next;
	block_split(block, size);				// on recoupe a la bonne taille
	return (1);
}

// le vrai realloc, sans le verrou
static void	*realloc_unlocked(void *ptr, size_t size)
{
	t_zone	*zone;
	t_block	*block;
	void	*new_ptr;

	if (ptr == NULL)							// realloc(NULL, size) cest juste un malloc
		return (malloc_unlocked(size));
	if (size == 0)								// realloc(ptr, 0) cest juste un free
	{
		free_unlocked(ptr);
		return (NULL);
	}
	block = block_find(ptr, &zone);				// on retrouve le bloc qui va avec ptr
	if (block == NULL || size > MAX_SIZE)		// pointeur inconnu ou taille enorme : NULL, pas de crash
		return (NULL);
	if (resize_in_place(zone, block, align_up(size, ALIGNMENT)))	// si ca rentre sur place
	{
		block->asked = size;
		return (ptr);							// on rend le meme pointeur
	}
	new_ptr = malloc_unlocked(size);			// sinon on prend un nouveau bloc plus grand
	if (new_ptr == NULL)
		return (NULL);							// si ca echoue lancien bloc bouge pas
	mem_copy(new_ptr, ptr, block->asked);		// on copie ce quil y avait dans lancien bloc
	free_unlocked(ptr);							// on free lancien bloc
	return (new_ptr);
}

void	*realloc(void *ptr, size_t size)
{
	void	*new_ptr;

	pthread_mutex_lock(&g_lock);			// on prend le verrou, un seul thread a la fois
	new_ptr = realloc_unlocked(ptr, size);	// il a besoin de malloc et free, cest pour ca quil y a les version _unlocked
	pthread_mutex_unlock(&g_lock);			// on le rend
	return (new_ptr);
}
