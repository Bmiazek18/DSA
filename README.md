# DSA — Algorytmy i Struktury Danych (C++)

Zbiór implementacji algorytmów i struktur danych w języku **C++** przygotowanych w ramach nauki / przedmiotu **Algorytmy i Struktury Danych**.

## Zawartość

| Plik | Opis |
| :--- | :--- |
| [`List_Scheduling.cpp`](./List_Scheduling.cpp) | Implementacja harmonogramowania zadań (*List Scheduling*) z dynamiczną tablicą zadań, własnym **Merge Sort** (LPT/SPT) oraz **Insertion Sort**, bez użycia STL. |
| [`TreapHouse.cpp`](./TreapHouse.cpp) | Implementacja zbalansowanego drzewa **Treap** (drzewo BST + kopiec losowy) z operacjami `split`, `merge`, `insert`, `erase` oraz sumą przedziałową (`range_sum`) dla zapytań o ceny w zakresie identyfikatorów `[id_min, id_max]`. |

## Kompilacja i uruchomienie

```bash
g++ -std=c++17 -O2 -Wall List_Scheduling.cpp -o list_scheduling
./list_scheduling

g++ -std=c++17 -O2 -Wall TreapHouse.cpp -o treap_house
./treap_house
```
