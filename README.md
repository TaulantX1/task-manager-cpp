# task-manager-cpp

Task Manager CLI in C++ — Veglat Bazë Softuerike (UP – FIEK).

## Modulet
- `src/task.hpp`, `src/task.cpp` — struktura dhe validimi i detyrave
- `src/storage.hpp`, `src/storage.cpp` — ruajtja dhe leximi i të dhënave
- `src/filter.hpp`, `src/filter.cpp` — filtrim dhe renditje
- `src/main.cpp` — ndërfaqja CLI (pika hyrëse)

## Kompilimi dhe ekzekutimi
g++ -std=c++17 -Wall -Wextra src/*.cpp -o task_manager
./task_manager

## Formati i të dhënave dhe vlerat valide
- Skedari i ruajtjes: `data/tasks.txt` (format `ID|TITULLI|PRIORITETI|STATUSI`, p.sh. `1|ABAA|MEDIUM|DOING`)
- Prioriteti: `LOW`, `MEDIUM`, `HIGH`
- Statusi: `TODO`, `DOING`, `DONE`
