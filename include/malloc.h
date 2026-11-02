#ifndef MALLOC_H
# define MALLOC_H

# include <stddef.h>
# include <stdint.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/mman.h>

# define ALIGNMENT	16			// toute les adresse quon rend sont des multiple de 16
# define TINY_MAX	128			// le "n" du sujet : de 1 a 128 octets ca va dans une zone TINY
# define SMALL_MAX	1024		// le "m" du sujet : de 129 a 1024 ca va dans une zone SMALL, au dessus cest LARGE
# define MIN_ALLOCS	100			// une zone TINY ou SMALL doit pouvoir contenir au moins 100 malloc
# define MAX_SIZE	PTRDIFF_MAX	// au dessus on refuse direct sinon les calcul de taille deborde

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

//---------------------------------------------------------------------------
// les 2 seul globale (le sujet en autorise 2)
extern t_zone			*g_zones;	// la liste de toute les zones
extern pthread_mutex_t	g_lock;		// le verrou pour les threads

#endif
