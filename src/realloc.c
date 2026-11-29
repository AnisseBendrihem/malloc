#include "malloc.h"

// essayer de faire rentrer size octets dans le bloc sans le bouger, return 1 si ca marche
static int	resize_in_place(t_zone *zone, t_block *block, size_t size)
{
	t_block	*next;

	if (get_type(size) != zone->type)		// la nouvelle taille change de type (genre TINY -> SMALL) : faut changer de zone
		return (0);
	if (block->size >= size)				// le bloc est deja assez grand, ya rien a faire
		return (1);
	next = block->next;
	if (next == NULL || !next->free)		// ya pas de bloc libre juste apres
		return (0);
	if (block->size + sizeof(t_block) + next->size < size)	// meme les 2 blocs coller cest trop petit
		return (0);
	block->size += sizeof(t_block) + next->size;	// on mange le bloc dapres et son en-tete
	block->next = next->next;
	block_split(block, size);				// on recoupe a la bonne taille
	return (1);
}

// ca rentre pas sur place : on prend un nouveau bloc, on copie dedans et on free lancien
static void	*move_block(t_block *block, void *ptr, size_t size)
{
	void	*new_ptr;

	new_ptr = malloc_unlocked(size);		// on prend un nouveau bloc de la bonne taille
	if (new_ptr == NULL)
		return (NULL);						// si ca echoue lancien bloc bouge pas
	if (size > block->asked)
		size = block->asked;				// on copie le plus petit des 2 : lancienne taille ou la nouvelle
	ft_memcpy(new_ptr, ptr, size);			// on copie ce quil y avait dans lancien bloc
	free_unlocked(ptr);						// on free lancien bloc
	return (new_ptr);
}

// le vrai realloc, sans le verrou
static void	*realloc_unlocked(void *ptr, size_t size)
{
	t_zone	*zone;
	t_block	*block;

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
		debug_log("realloc", ptr, size);		// bonus : si MALLOC_LOG=1 on print le realloc sur place
		return (ptr);							// on rend le meme pointeur
	}
	return (move_block(block, ptr, size));		// sinon on demenage dans un nouveau bloc
}

void	*realloc(void *ptr, size_t size)
{
	void	*new_ptr;

	pthread_mutex_lock(&g_lock);			// on prend le verrou, un seul thread a la fois
	new_ptr = realloc_unlocked(ptr, size);	// il a besoin de malloc et free, cest pour ca quil y a les version _unlocked
	pthread_mutex_unlock(&g_lock);			// on le rend
	return (new_ptr);
}
