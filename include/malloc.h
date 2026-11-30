#ifndef MALLOC_H
# define MALLOC_H

# include <stddef.h>
# include <stdint.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/mman.h>
# include "libft.h"				// ma libft : ft_memcpy, ft_memset, ft_bzero, ft_putstr_fd

# define ALIGNMENT	16			// toute les adresse quon rend sont des multiple de 16
# define TINY_MAX	128			// le "n" du sujet : de 1 a 128 octets ca va dans une zone TINY
# define SMALL_MAX	1024		// le "m" du sujet : de 129 a 1024 ca va dans une zone SMALL, au dessus cest LARGE
# define MIN_ALLOCS	100			// une zone TINY ou SMALL doit pouvoir contenir au moins 100 malloc
# define MAX_SIZE	PTRDIFF_MAX	// au dessus on refuse direct sinon les calcul de taille deborde
# define DUMP_MAX	64			// show_alloc_mem_ex montre au max 64 octets par bloc

typedef enum e_type
{
	TINY,
	SMALL,
	LARGE
}	t_type;

// un bloc = cet en-tete (32 octets) et juste apres ya les octets du user
typedef struct s_block
{
	size_t			size;	// la place dispo apres len-tete (toujours un multiple de 16)
	size_t			asked;	// la taille que le user a demander (pour show_alloc_mem)
	int				free;	// 1 = le bloc est libre, 0 = il est utiliser
	struct s_block	*next;	// le bloc dapres dans la meme zone (NULL si cest le dernier)
}	t_block;

// une zone = un appel a mmap, ca commence par cet en-tete (32 octets) et apres ya les blocs
typedef struct s_zone
{
	t_type			type;	// TINY, SMALL ou LARGE
	size_t			size;	// la taille total de la zone (un multiple de la taille dune page)
	t_block			*blocks;	// le premier bloc de la zone
	struct s_zone	*next;	// la zone dapres (la liste est trier par adresse)
}	t_zone;

// tout ce que malloc doit retenir, ranger dans une seul globale
typedef struct s_heap
{
	t_zone	*zones;		// la liste de toute les zones
	int		env_read;	// 1 quand on a deja lu les variable denvironnement
	int		log;		// MALLOC_LOG=1 : print chaque malloc / free / realloc
	int		scribble;	// MALLOC_SCRIBBLE=1 : rempli les blocs de 0xAA au malloc et de 0x55 au free
	int		leaks;		// MALLOC_LEAKS=1 : print ce qui a jamais ete free a la fin du programme
}	t_heap;

//---------------------------------------------------------------------------
// les 2 seul globale (le sujet en autorise 2)
extern t_heap			g_heap;		// les zones + les options de debug
extern pthread_mutex_t	g_lock;		// le verrou pour les threads

//---------------------------------------------------------------------------
// les fonctions du sujet
void	*malloc(size_t size);
void	free(void *ptr);
void	*realloc(void *ptr, size_t size);
void	show_alloc_mem(void);

// bonus
void	show_alloc_mem_ex(void);

// pas dans le sujet mais obliger pour que les vrai programme marche (extras.c)
void	*calloc(size_t count, size_t size);
void	*reallocarray(void *ptr, size_t count, size_t size);
size_t	malloc_usable_size(void *ptr);

// les version sans verrou, a appeler quand on a deja pris g_lock
void	*malloc_unlocked(size_t size);
void	free_unlocked(void *ptr);

// zone.c
t_type	get_type(size_t size);
t_zone	*zone_new(t_type type, size_t size);
void	zone_remove(t_zone *zone);

// block.c
t_block	*block_find_free(t_type type, size_t size);
t_block	*block_find(void *ptr, t_zone **zone);
void	block_split(t_block *block, size_t size);
void	block_merge(t_zone *zone);

// debug.c (bonus)
void	debug_log(char *name, void *ptr, size_t size);
void	debug_malloc(void *ptr, size_t size);
void	debug_free(void *ptr, size_t size);

// utils.c
size_t	align_up(size_t size, size_t multiple);
void	print_number(size_t number, size_t base);
void	print_address(void *address);
void	print_zone(t_zone *zone);

#endif
