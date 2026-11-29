#include "malloc.h"

// bonus : les variable denvironnement de debug
//   MALLOC_LOG=1      print chaque malloc / free / realloc
//   MALLOC_SCRIBBLE=1 rempli les blocs de 0xAA au malloc et de 0x55 au free
//   MALLOC_LEAKS=1    print ce qui a jamais ete free a la fin du programme

//---------------------------------------------------------------------------

// return 1 si la variable denvironnement existe et quelle est pas vide ni a 0
static int	env_is_on(char *name)
{
	char	*value;

	value = getenv(name);				// getenv est autoriser pour les bonus, et il appelle pas malloc
	return (value != NULL && value[0] != '\0' && value[0] != '0');
}

// lire les variable denvironnement une seul fois, au premier malloc
static void	debug_init(void)
{
	g_heap.env_read = 1;				// pour pas les relire a chaque malloc
	g_heap.log = env_is_on("MALLOC_LOG");
	g_heap.scribble = env_is_on("MALLOC_SCRIBBLE");
	g_heap.leaks = env_is_on("MALLOC_LEAKS");
}

// si MALLOC_LOG=1 on print lappel : malloc : 0xA0040 : 42 bytes
void	debug_log(char *name, void *ptr, size_t size)
{
	if (!g_heap.log)
		return ;
	ft_putstr_fd(name, 1);
	ft_putstr_fd(" : ", 1);
	print_address(ptr);
	ft_putstr_fd(" : ", 1);
	print_number(size, 10);
	ft_putstr_fd(" bytes\n", 1);
}

// appeler a la fin de chaque malloc
void	debug_malloc(void *ptr, size_t size)
{
	if (!g_heap.env_read)
		debug_init();					// au tout premier malloc on lit les variable
	if (g_heap.scribble)
		ft_memset(ptr, 0xAA, size);		// si le user lit sans avoir ecrit il verra des AA : il a oublier dinitialiser
	debug_log("malloc", ptr, size);
}

// appeler au debut de chaque free
void	debug_free(void *ptr, size_t size)
{
	if (g_heap.scribble)
		ft_memset(ptr, 0x55, size);		// si le user lit apres le free il verra des 55 : cest un use after free
	debug_log("free", ptr, size);
}
