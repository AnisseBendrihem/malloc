#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>

void	show_alloc_mem(void);
void	show_alloc_mem_ex(void);

static void	title(const char *str)
{
	write(1, "\n=== ", 5);
	write(1, str, strlen(str));
	write(1, " ===\n", 5);
}

static void	check(const char *what, int ok)
{
	write(1, what, strlen(what));
	if (ok)
		write(1, " : OK\n", 6);
	else
		write(1, " : ERREUR\n", 10);
}

static void	test_three_types(void)
{
	char	*tiny;
	char	*small;
	char	*large;

	title("1. Un malloc de chaque type");
	tiny = malloc(42);
	small = malloc(500);
	large = malloc(50000);
	strcpy(tiny, "bonjour");
	show_alloc_mem();
	check("alignement sur 16", (uintptr_t)tiny % 16 == 0
		&& (uintptr_t)small % 16 == 0 && (uintptr_t)large % 16 == 0);
	title("2. Apres free du SMALL et du LARGE");
	free(small);
	free(large);
	show_alloc_mem();
	free(tiny);
}

static void	test_realloc(void)
{
	char	*ptr;
	char	*bigger;

	title("3. realloc");
	ptr = malloc(16);
	strcpy(ptr, "42 Paris");
	bigger = realloc(ptr, 100);
	check("grandit sur place (meme adresse)", bigger == ptr);
	bigger = realloc(bigger, 5000);
	check("TINY -> LARGE : deplace", bigger != ptr);
	check("donnees conservees", strcmp(bigger, "42 Paris") == 0);
	show_alloc_mem();
	free(bigger);
}

static void	test_errors(void)
{
	char	*ptr;
	int		on_stack;

	title("4. Erreurs : rien ne doit planter");
	ptr = malloc(10);
	free(NULL);
	free(ptr);
	free(ptr);
	free(ptr + 3);
	free(&on_stack);
	check("double free, pointeurs invalides", 1);
	check("realloc pointeur invalide = NULL", realloc(&on_stack, 10) == NULL);
	check("malloc trop grand = NULL", malloc(SIZE_MAX) == NULL);
	ptr = malloc(0);
	check("malloc(0) rend un pointeur", ptr != NULL);
	free(ptr);
}

static void	test_many(void)
{
	char	*ptrs[1000];
	int		i;

	title("5. 1000 mallocs, puis tout liberer");
	i = 0;
	while (i < 1000)
	{
		ptrs[i] = malloc(1 + i % 1024);
		memset(ptrs[i], i, 1 + i % 1024);
		i++;
	}
	i = 0;
	while (i < 1000)
		free(ptrs[i++]);
	show_alloc_mem();
}

static void	test_bonus(void)
{
	char	*a;
	char	*b;
	char	*c;

	title("6. Bonus : show_alloc_mem_ex (dump hexa + blocs libres)");
	a = malloc(42);
	b = malloc(20);
	c = malloc(100);
	strcpy(a, "bonjour la soutenance");
	strcpy(b, "42");
	memset(c, 'A', 100);
	free(b);
	show_alloc_mem_ex();
	free(a);
	free(c);
}

int	main(void)
{
	test_three_types();
	test_realloc();
	test_errors();
	test_many();
	test_bonus();
	return (0);
}
