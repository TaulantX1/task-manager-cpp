#include "filter.hpp"
#include "storage.hpp"
#include "task.hpp"
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {
void printTasks(const std::vector<Task>& tasks) {
    if (tasks.empty()) {
        std::cout << "\nNuk ka detyra per t'u shfaqur.\n";
        return;
    }

    std::cout << "\n===== DETYRAT =====\n";
    for (const Task& task : tasks) {
        std::cout << "ID: " << task.id
                  << " | Titulli: " << task.title
                  << " | Prioriteti: " << task.priority
                  << " | Statusi: " << task.status << "\n";
    }
}

void clearStdin() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
} // namespace

int main() {
    const std::string filename = "data/tasks.txt";
    std::vector<Task> tasks = loadTasks(filename);

    int choice = -1;
    do {
        std::cout << "\n===== TASK MANAGER CLI =====\n";
        std::cout << "1. Shto detyre\n";
        std::cout << "2. Shfaq te gjitha detyrat\n";
        std::cout << "3. Filtro sipas statusit (TODO/DOING/DONE)\n";
        std::cout << "4. Filtro sipas prioritetit (LOW/MEDIUM/HIGH)\n";
        std::cout << "5. Rendit sipas prioritetit (HIGH -> LOW)\n";
        std::cout << "6. Rendit sipas ID\n";
        std::cout << "7. Ruaj detyrat\n";
        std::cout << "0. Ruaj dhe dil\n";
        std::cout << "Zgjedhja: ";

        if (!(std::cin >> choice)) {
            clearStdin();
            std::cout << "Shkruaj nje numer te vlefshem.\n";
            continue;
        }
        clearStdin();

        switch (choice) {
            case 1: {
                Task task{};
                int maxId = 0;
                for (const Task& existing : tasks) {
                    if (existing.id > maxId) {
                        maxId = existing.id;
                    }
                }
                task.id = maxId + 1;

                std::cout << "Titulli: ";
                std::getline(std::cin, task.title);

                std::cout << "Prioriteti (LOW/MEDIUM/HIGH): ";
                std::getline(std::cin, task.priority);

                std::cout << "Statusi (TODO/DOING/DONE): ";
                std::getline(std::cin, task.status);

                if (task.title.empty() ||
                    task.title.find('|') != std::string::npos ||
                    !isValidPriority(task.priority) ||
                    !isValidStatus(task.status)) {
                    std::cout << "Te dhenat nuk jane valide.\n";
                    break;
                }

                tasks.push_back(task);
                std::cout << "Detyra u shtua.\n";
                break;
            }
            case 2:
                printTasks(tasks);
                break;
            case 3: {
                std::string status;
                std::cout << "Statusi (TODO/DOING/DONE): ";
                std::getline(std::cin, status);
                printTasks(filterByStatus(tasks, status));
                break;
            }
            case 4: {
                std::string priority;
                std::cout << "Prioriteti (LOW/MEDIUM/HIGH): ";
                std::getline(std::cin, priority);
                printTasks(filterByPriority(tasks, priority));
                break;
            }
            case 5:
                sortByPriority(tasks, true);
                printTasks(tasks);
                break;
            case 6:
                sortById(tasks, true);
                printTasks(tasks);
                break;
            case 7:
                if (saveTasks(filename, tasks)) {
                    std::cout << "U ruajten ne " << filename << ".\n";
                } else {
                    std::cout << "Gabim gjate ruajtjes.\n";
                }
                break;
            case 0:
                if (saveTasks(filename, tasks)) {
                    std::cout << "U ruajten. Dalje...\n";
                } else {
                    std::cout << "Kujdes: gabim gjate ruajtjes ne dalje.\n";
                }
                break;
            default:
                std::cout << "Zgjedhje e pavlefshme.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}