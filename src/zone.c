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
