# Notes — `libs-c_utils`

*Consolidé depuis les notes de `.obsidian/` (déplacées à la racine du coffre).*


---
## README

# Vault Obsidian — `libs/c_utils`

Bienvenue dans le vault Obsidian de **c_utils**, la bibliothèque d'utilitaires C du projet Abyssal.

## À propos de ce dossier

`libs/c_utils` contient une **petite bibliothèque C réutilisable** du projet : des helpers de chaînes de caractères et (à venir) des helpers d'entrée/sortie fichiers. Ce n'est pas une bibliothèque spécialisée moteur ou graphique : ce sont des fonctions utiles en C en général, pouvant servir à plusieurs composants du projet (moteur, lanceur, jeux, outils).

Elle est compilée en statique et en dynamique (`libc_utils.a`, `libc_utils.dll`) avec un fichier pkg-config (`c_utils.pc`), et consommée installée (`make install`, préfixe `C:/msys64/usr/local`). Aucune dépendance n'est vendored ; elle ne dépend d'aucune autre bibliothèque du projet.

## Notes du vault

- « README du dossier » (voir la section de cette note consolidée) — index de ce vault et contenu du dossier `libs/c_utils/`
- « Fonctionnement » (voir la section de cette note consolidée) — ce que fait réellement c_utils (stprintf, is_string_in_strings_array, placeholder IO)
- « Architecture » (voir la section de cette note consolidée) — fichiers publics, précautions, dépendances
- « IDEA » (voir la section de cette note consolidée) — intention de cette bibliothèque utilitaire

## Liens vers le workspace

- [Workspace principal (vault racine)](../../../.obsidian/Abyssal Engine/README.md)
- [Moteur](../../abyssal-engine/engine/README.md]

## Graph de dépendances internes

Voir le dossier `graphify-out/` à côté : `/graphify` scoped sur `libs/c_utils/` uniquement (aucune dépendance vers les autres bibliothèques du projet ; la libc standard non graphée).


---
## Architecture

# Architecture — `libs/c_utils`

```text
inc/c_utils/c_utils.h        (parapluie : inclut IO_utils.h + string_utils.h)
├── inc/c_utils/IO_utils.h        macros PRINT_SIZE_T, C_UTILS_API (placeholder, aucune fonction)
└── inc/c_utils/string_utils.h    stprintf() + is_string_in_strings_array()

src/string_utils.c  implémentation de stprintf et is_string_in_strings_array
src/IO_utils.c      placeholder (aucune fonction définie)
src/tst.c  src/main.c

Limite externe (non graphée) : libc standard.
Aucune dépendance vers les autres bibliothèques du projet (engine, launcher, vulkan_utils, …).
```

## Fichiers publics installés

- `include/c_utils/c_utils.h`
- `include/c_utils/IO_utils.h`
- `include/c_utils/string_utils.h`
- `lib/libc_utils.a`, `lib/libc_utils.dll`, `lib/libc_utils.dll.a`
- `lib/pkgconfig/c_utils.pc`


---
## Fonctionnement

# Fonctionnement — `libs/c_utils`

Ce document décrit ce que fait réellement la bibliothèque **c_utils** telle qu'implémentée dans ce dossier.

## Rôle

c_utils est une bibliothèque d'**utilitaires C généraux** (chaînes et, à terme, E/S fichiers). Elle n'est pas liée au moteur ou à la 3D : ce sont des fonctions utiles en C en général, destinées à être réutilisées par plusieurs composants du projet.

## Fonctions (`src/string_utils.c`, déclarées dans `inc/c_utils/string_utils.h`)

| Fonction | Rôle |
|---|---|
| `stprintf(char **_Dest, const char *_Format, ...)` | Formate une chaîne dans un tampon nouvellement alloué (sprintf-like). L'appelant doit `free()` le résultat. Renvoie le nombre de caractères écrits (hors NUL) ou une valeur négative en cas d'erreur de dimensionnement. |
| `is_string_in_strings_array(const char* searched_string, char** strings_array, size_t size)` | Renvoie l'index de la première chaîne égale (`strcmp`) à `searched_string`, ou `-1` si absente / si un argument est NULL. |

## Placeholder (`src/IO_utils.c`, déclaré dans `inc/c_utils/IO_utils.h`)

`IO_utils.h` définit actuellement uniquement les macros de plateforme `PRINT_SIZE_T` et `C_UTILS_API` (visibilité/DLL import-export). Aucune fonction d'E/S n'est déclarée ni définie à ce jour : c'est un placeholder. Il faut confirmer si ce fichier doit gagner des déclarations.

## Parapluie (`inc/c_utils/c_utils.h`)

Inclut `IO_utils.h` et `string_utils.h`. Le bloc `extern "C"` qui l'entoure est vide (les includes sont placés avant) ; les sous-en-têtes se gardent eux-mêmes.

## Précautions documentées (dans les en-têtes)

- `stprintf()` dimensionne le tampon par un premier `vsnprintf()` puis le remplit par un `vsprintf()` non borné : sûrs uniquement si les deux passes produisent la même sortie. Le résultat de `malloc()` n'est pas vérifié.
- `is_string_in_strings_array()` : la vérification `size < 0` ne s'applique jamais à un `size_t` ; un élément NULL du tableau passerait à `strcmp()` (comportement indéfini).

## Dépendances

Aucune dépendance vers les autres bibliothèques du projet. Limite externe (non graphée) : la libc standard.

## Tests

`tst/000_test_main.cpp` et `tst/001_test_string_utils.cpp` (Catch2).


---
## IDEA

# IDEA — `libs/c_utils`

Intention de c_utils : fournir des **utilitaires C généraux et réutilisables** (chaînes, puis E/S fichiers) que n'importe quel composant du projet peut appeler, sans que cette bibliothèque ne connaisse le moteur, la 3D ou une plateforme particulière.

## Principes

- Bibliothèque utilitaire générale, pas spécialisée moteur/graphique.
- Aucune dépendance vers les autres bibliothèques du projet.
- API C claire, documentée en français et anglais.
- Précautions de sécurité documentées dans les en-têtes (malloc non vérifié, etc.).

## Statut

Première version : `stprintf()` et `is_string_in_strings_array()` implémentés ; `IO_utils` est un placeholder en attente de confirmation.

