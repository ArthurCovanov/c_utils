# Graphe des dépendances internes — `libs/c_utils`

Ce document présente les dépendances entre les modules **de cette bibliothèque uniquement**. Aucune dépendance vers les autres bibliothèques du projet (`libs/vulkan_utils`, `engine/`, …).

## Modules

| Répertoire | Fichiers principaux | Rôle | Dépendances internes | Dépendances externes |
|---|---|---|---|---|
| `inc/c_utils/` | `IO_utils.h`, `string_utils.h`, `tst.h`, `c_utils.h` | En-têtes publiques | none | libc |
| `src/` | `IO_utils.c`, `string_utils.c`, `tst.c` | Implémentation | `inc/c_utils/` | libc |
| `tst/` | `000_test_main.cpp`, `001_test_string_utils.cpp` | Tests Catch2 | `inc/c_utils/`, `src/` | Catch2 |

Le graphe visuel produit par `graphify` se trouve sous `graphify-out/graph.html` (voir `graphify-out/GRAPH_REPORT.md`).

**Graphe actuel** : 25 nœuds · 37 arêtes · 5 communautés (généré le 2026-12-01 depuis le commit `f1777617`). Construit avec `graphify extract --code-only` ; répertoires de build (`bin/`, `bld/`, `obj/`) et libc standard exclus. Aucune dépendance vers les autres bibliothèques du projet. Rafraîchir avec `graphify update .` après des changements de code.
