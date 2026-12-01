# malloc

Réécriture de `malloc`, `free` et `realloc` en C, dans une bibliothèque partagée qui
remplace celle du système. La mémoire est demandée au noyau avec `mmap`, découpée en
blocs, puis rendue avec `munmap`. Projet de l'École 42.

## Utilisation

```bash
make          # compile la libft puis libft_malloc_$HOSTTYPE.so et le lien libft_malloc.so
make test     # lance le programme de test
make fclean   # supprime tout ce qui a été compilé
```

Pour faire tourner n'importe quel programme avec ce malloc à la place de celui du système :

```bash
LD_PRELOAD=./libft_malloc.so ls -la
```

## Comment ça marche

`mmap` est lent et ne donne que des pages entières (4096 octets). On ne peut donc pas
l'appeler à chaque `malloc(10)` : on demande une grande **zone** d'un coup, puis on la
découpe en **blocs**.

```
g_heap.zones ──> [ zone TINY ] ──> [ zone SMALL ] ──> [ zone LARGE ] ──> NULL
                      │
                      └─ [en-tête zone][en-tête bloc|données][en-tête bloc|données][ bloc libre ... ]
                                                    ▲
                                                    └── l'adresse rendue par malloc
```

| Type  | Taille d'un malloc  | Taille de la zone         | Contenu            |
|-------|---------------------|---------------------------|--------------------|
| TINY  | 1 à 128 octets      | 16 384 octets (4 pages)   | au moins 100 blocs |
| SMALL | 129 à 1024 octets   | 106 496 octets (26 pages) | au moins 100 blocs |
| LARGE | plus de 1024 octets | un `mmap` par allocation  | un seul bloc       |

1. **malloc** : arrondit la taille au multiple de 16 (alignement), cherche le premier bloc
   libre assez grand dans une zone du bon type, le coupe à la bonne taille et rend l'adresse
   juste après son en-tête. S'il n'y a pas de bloc libre, une nouvelle zone est créée.
2. **free** : retrouve le bloc à partir du pointeur, le marque libre, recolle les blocs
   libres voisins (défragmentation) et rend la zone au système si elle est vide.
3. **realloc** : agrandit le bloc sur place si le bloc suivant est libre, sinon déplace les
   données dans un nouveau bloc.

Un pointeur inconnu ou déjà libéré est ignoré : `free` et `realloc` ne lisent jamais un
en-tête à une adresse qui ne vient pas de ce malloc.

## Voir la mémoire

`show_alloc_mem()` affiche les zones et les blocs utilisés, par adresse croissante :

```
LARGE : 0x7FE83299E000
0x7FE83299E040 - 0x7FE8329AA390 : 50000 bytes
SMALL : 0x7FE8329AB000
0x7FE8329AB040 - 0x7FE8329AB234 : 500 bytes
TINY : 0x7FE8329C5000
0x7FE8329C5040 - 0x7FE8329C506A : 42 bytes
Total : 50542 bytes
```

## Bonus

- **Thread-safe** : un mutex protège chaque appel.
- **Défragmentation** : les blocs libres voisins sont fusionnés à chaque `free`.
- **`show_alloc_mem_ex()`** : affiche en plus la taille des zones, les blocs libres, la
  taille réelle de chaque bloc et un dump hexadécimal de son contenu.

```
TINY : 0x7F532FC89000 (zone size 16384)
0x7F532FC89040 - 0x7F532FC8906A : 42 bytes (block size 48)
  0x7F532FC89040  62 6F 6E 6A 6F 75 72 20 6C 61 20 73 6F 75 74 65  bonjour la soute
  0x7F532FC89050  6E 61 6E 63 65 00 00 00 02 00 00 00 00 00 00 00  nance...........
0x7F532FC89090 : free block of 32 bytes
```

- **Variables d'environnement de debug** :

| Variable            | Effet |
|---------------------|-------|
| `MALLOC_LOG=1`      | affiche chaque `malloc`, `free` et `realloc` |
| `MALLOC_SCRIBBLE=1` | remplit les blocs de `0xAA` au `malloc` et de `0x55` au `free` |
| `MALLOC_LEAKS=1`    | affiche à la fin du programme ce qui n'a jamais été libéré |

```bash
MALLOC_LOG=1 LD_PRELOAD=./libft_malloc.so ls
```

## Fichiers

| Fichier                   | Rôle |
|---------------------------|------|
| `include/malloc.h`        | les structures `t_zone`, `t_block`, `t_heap` et les constantes |
| `src/malloc.c`            | `malloc` |
| `src/free.c`              | `free` |
| `src/realloc.c`           | `realloc` |
| `src/zone.c`              | créer une zone avec `mmap`, la rendre avec `munmap` |
| `src/block.c`             | chercher, couper et fusionner les blocs |
| `src/show_alloc_mem.c`    | `show_alloc_mem` |
| `src/show_alloc_mem_ex.c` | bonus : `show_alloc_mem_ex` |
| `src/debug.c`             | bonus : les variables d'environnement |
| `src/extras.c`            | `calloc`, `reallocarray`, `malloc_usable_size` pour les vrais programmes |
| `src/utils.c`             | arrondi et affichage des nombres |
| `libft/`                  | ma libft |
| `test/test.c`             | programme de test |

Testé sous Linux (x86_64).
