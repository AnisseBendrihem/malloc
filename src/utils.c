#include "malloc.h"

// arrondir size au multiple au dessus : align_up(42, 16) = 48, align_up(48, 16) = 48
size_t	align_up(size_t size, size_t multiple)
{
	return ((size + multiple - 1) / multiple * multiple);
}

// copier len octets de src vers dst (comme memcpy)
void	mem_copy(void *dst, const void *src, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		((char *)dst)[i] = ((const char *)src)[i];
		i++;
	}
}

// mettre len octets a 0 (comme bzero)
void	mem_zero(void *dst, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		((char *)dst)[i] = 0;
		i++;
	}
}
