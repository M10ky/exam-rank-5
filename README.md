# Rank 5 — solutions commentées

| Dossier    | Langage | Fichiers à rendre | Compilation |
|------------|---------|-------------------|-------------|
| `polyset/` | C++98   | searchable_array_bag.{hpp,cpp}, searchable_tree_bag.{hpp,cpp}, set.{hpp,cpp} | `c++ -Wall -Wextra -Werror -std=c++98 *.cpp` puis `./a.out 5 3 8 3 1` |
| `vect2/`   | C++98   | vect2.{hpp,cpp} | `c++ -Wall -Wextra -Werror -std=c++98 *.cpp` |
| `bigint/`  | C++98   | bigint.{hpp,cpp} | `c++ -Wall -Wextra -Werror -std=c++98 *.cpp` |
| `life/`    | C       | life.c, life.h | `cc -Wall -Wextra -Werror *.c -o life` puis `echo 'dxss' \| ./life 3 3 1` |
| `bsq/`     | C       | bsq.c, bsq.h | `cc -Wall -Wextra -Werror *.c -o bsq` puis `./bsq example_file` |

Dans `polyset/`, les fichiers `bag.hpp`, `searchable_bag.hpp`, `array_bag.*`, `tree_bag.*` et `main.cpp`
sont normalement FOURNIS par l'examen : ils ont été reconstruits ici seulement pour pouvoir compiler et tester.
Les `main.cpp` de vect2 et bigint sont ceux du sujet.
