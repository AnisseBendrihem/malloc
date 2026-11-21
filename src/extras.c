#include "malloc.h"

// ces 3 fonctions sont pas dans le sujet mais sans elles les vrai programme (ls, vim...) crash :
// ils appelle celle de la libc qui lit nos blocs comme si cetait les siens

//---------------------------------------------------------------------------

// calloc = malloc(count * size) + tout mettre a 0
void	*calloc(size_t count, size_t size)
{
	void	*ptr;

	if (size != 0 && count > MAX_SIZE / size)	// verif que count * size deborde pas
		return (NULL);
	pthread_mutex_lock(&g_lock);				// on prend le verrou
	ptr = malloc_unlocked(count * size);
	if (ptr != NULL)
		mem_zero(ptr, count * size);			// on met tout a 0
	pthread_mutex_unlock(&g_lock);				// on le rend
	return (ptr);
}

// reallocarray = realloc(ptr, count * size)
void	*reallocarray(void *ptr, size_t count, size_t size)
{
	if (size != 0 && count > MAX_SIZE / size)	// verif que count * size deborde pas
		return (NULL);
	return (realloc(ptr, count * size));
}

// return la vrai place dispo derriere ptr (0 si on connait pas ptr)
size_t	malloc_usable_size(void *ptr)
{
	t_zone	*zone;
	t_block	*block;
	size_t	size;

	pthread_mutex_lock(&g_lock);		// on prend le verrou
	block = block_find(ptr, &zone);		// on retrouve le bloc qui va avec ptr
	size = 0;
	if (block != NULL)
		size = block->size;
	pthread_mutex_unlock(&g_lock);		// on le rend
	return (size);
}
