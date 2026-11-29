#include "malloc.h"

t_heap			g_heap = {NULL, 0, 0, 0, 0};			// pas de zone au debut, et les options de debug a 0
pthread_mutex_t	g_lock = PTHREAD_MUTEX_INITIALIZER;		// le verrou pour les threads

//---------------------------------------------------------------------------

// trouver un bloc libre dau moins size octets
static t_block	*get_free_block(t_type type, size_t size)
{
	t_zone	*zone;
	t_block	*block;

	if (type != LARGE)							// une zone LARGE sert qua un seul malloc donc on cherche pas dedans
	{
		block = block_find_free(type, size);	// on cherche dans les zones qui existe deja
		if (block != NULL)
			return (block);						// on en a trouver un, pas besoin de mmap
	}
	zone = zone_new(type, size);				// sinon on demande une nouvelle zone au systeme
	if (zone == NULL)
		return (NULL);							// mmap a echouer
	return (zone->blocks);						// le premier bloc de la nouvelle zone est libre
}

// le vrai malloc, sans le verrou
void	*malloc_unlocked(size_t size)
{
	t_type	type;
	t_block	*block;
	size_t	asked;

	if (size > MAX_SIZE)					// verif si la taille est pas enorme, sinon on refuse direct
		return (NULL);
	asked = size;							// on garde la taille demander pour show_alloc_mem
	if (size == 0)
		size = 1;							// malloc(0) rend quand meme un vrai pointeur quon peut free
	size = align_up(size, ALIGNMENT);		// on arrondi au multiple de 16 au dessus (42 -> 48)
	type = get_type(size);					// TINY, SMALL ou LARGE selon la taille
	block = get_free_block(type, size);		// on recupere un bloc libre assez grand
	if (block == NULL)
		return (NULL);						// plus de memoire
	if (type != LARGE)
		block_split(block, size);			// on coupe le bloc, le reste redevient un bloc libre
	block->free = 0;						// on dit que le bloc est utiliser
	block->asked = asked;
	debug_malloc(block + 1, asked);			// bonus : les options de debug (log et scribble)
	return (block + 1);						// ladresse quon rend est juste apres len-tete
}

void	*malloc(size_t size)
{
	void	*ptr;

	pthread_mutex_lock(&g_lock);		// on prend le verrou, un seul thread a la fois
	ptr = malloc_unlocked(size);
	pthread_mutex_unlock(&g_lock);		// on le rend
	return (ptr);
}
