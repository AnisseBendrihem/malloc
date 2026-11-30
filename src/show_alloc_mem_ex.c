#include "malloc.h"

// print un octet en hexa sur 2 chiffres : 0A, FF
static void	print_byte(unsigned char byte)
{
	write(1, &"0123456789ABCDEF"[byte / 16], 1);	// le chiffre de gauche
	write(1, &"0123456789ABCDEF"[byte % 16], 1);	// le chiffre de droite
}

// print les octets en texte a la fin dune ligne du dump : bonjour.
static void	dump_text(unsigned char *data, size_t len)
{
	size_t	i;

	ft_putstr_fd(" ", 1);
	i = 0;
	while (i < len)
	{
		if (ft_isprint(data[i]))
			ft_putchar_fd((char)data[i], 1);	// si cest un caractere affichable on le print
		else
			ft_putchar_fd('.', 1);			// sinon un point
		i++;
	}
	ft_putstr_fd("\n", 1);
}

// print une ligne du dump : ladresse, 16 octets en hexa, puis les meme en texte
//   0xA0040  62 6F 6E 6A 6F 75 72 00   bonjour.
static void	dump_line(unsigned char *data, size_t len)
{
	size_t	i;

	if (len > 16)
		len = 16;							// 16 octets max par ligne
	ft_putstr_fd("  ", 1);
	print_address(data);
	ft_putstr_fd("  ", 1);
	i = 0;
	while (i < 16)
	{
		if (i < len)
			print_byte(data[i]);			// loctet en hexa
		else
			ft_putstr_fd("  ", 1);			// la ligne est pas pleine : des espaces pour rester aligner
		ft_putstr_fd(" ", 1);
		i++;
	}
	dump_text(data, len);					// puis les meme octets en texte
}

// print un bloc utiliser : la ligne normal + la vrai taille du bloc + le dump de ses octets
static void	show_block_ex(t_block *block)
{
	unsigned char	*data;
	size_t			len;
	size_t			i;

	data = (unsigned char *)(block + 1);	// le debut des donnees (juste apres len-tete)
	print_address(data);
	ft_putstr_fd(" - ", 1);
	print_address(data + block->asked);
	ft_putstr_fd(" : ", 1);
	print_number(block->asked, 10);
	ft_putstr_fd(" bytes (block size ", 1);
	print_number(block->size, 10);			// la vrai place du bloc (arrondi a 16)
	ft_putstr_fd(")\n", 1);
	len = block->asked;
	if (len > DUMP_MAX)
		len = DUMP_MAX;						// on dump pas plus de 64 octets par bloc
	i = 0;
	while (i < len)
	{
		dump_line(data + i, len - i);		// une ligne de 16 octets
		i += 16;
	}
}

// print une zone avec TOUT ses blocs : les utiliser (avec le dump) et les libre
static void	show_zone_ex(t_zone *zone)
{
	t_block	*block;

	print_zone(zone);						// le type de la zone et son adresse
	ft_putstr_fd(" (zone size ", 1);
	print_number(zone->size, 10);			// la taille total de la zone
	ft_putstr_fd(")\n", 1);
	block = zone->blocks;
	while (block != NULL)					// on parcour tout les blocs de la zone
	{
		if (block->free)					// bloc libre : juste son adresse et sa taille
		{
			print_address(block + 1);
			ft_putstr_fd(" : free block of ", 1);
			print_number(block->size, 10);
			ft_putstr_fd(" bytes\n", 1);
		}
		else
			show_block_ex(block);			// bloc utiliser : avec le dump
		block = block->next;
	}
}

// bonus : comme show_alloc_mem mais avec plus de detail
// on voit la taille des zones, les blocs libre, la vrai taille des blocs et ce quil y a dedans
void	show_alloc_mem_ex(void)
{
	t_zone	*zone;

	pthread_mutex_lock(&g_lock);		// on prend le verrou pour que personne touche aux zones pendant quon print
	zone = g_heap.zones;
	while (zone != NULL)				// les zones sont deja trier par adresse
	{
		show_zone_ex(zone);
		zone = zone->next;
	}
	pthread_mutex_unlock(&g_lock);		// on le rend
}
