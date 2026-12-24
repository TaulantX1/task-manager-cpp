
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

// Struktura e detyres
struct Task {
    int id;
    string title;
    string priority;
    string status;
};

// Kontrollimi i prioritetit
bool isValidPriority(const string& priority) {
    return priority == "LOW" ||
           priority == "MEDIUM" ||
           priority == "HIGH";
}

// Kontrollimi i statusit
bool isValidStatus(const string& status) {
    return status == "TODO" ||
           status == "DOING" ||
           status == "DONE";
}

// Ruajtja e detyrave ne fajll
bool saveTasks(const string& filename,
               const vector<Task>& tasks) {
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Gabim gjate hapjes se fajllit!\n";
        return false;
    }

    for (const Task& task : tasks) {
        file << task.id << "|"
             << task.title << "|"
             << task.priority << "|"
             << task.status << "\n";
    }

    file.close();
    return true;
}

// Ngarkimi i detyrave nga fajlli
vector<Task> loadTasks(const string& filename) {
    vector<Task> tasks;
    ifstream file(filename);

    if (!file.is_open()) {
        return tasks;
    }

    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string idText;
        Task task;

        if (!getline(ss, idText, '|') ||
            !getline(ss, task.title, '|') ||
            !getline(ss, task.priority, '|') ||
            !getline(ss, task.status, '|')) {
            continue;
        }

        try {
            task.id = stoi(idText);
        }
        catch (...) {
            continue;
        }

        if (task.id <= 0 ||
            !isValidPriority(task.priority) ||
            !isValidStatus(task.status)) {
            continue;
        }

        tasks.push_back(task);
    }

    file.close();
    return tasks;
}

// Shfaqja e detyrave
void displayTasks(const vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "\nNuk ka detyra te regjistruara.\n";
        return;
    }

    cout << "\n--- LISTA E DETYRAVE ---\n";

    for (const Task& task : tasks) {
        cout << "ID: " << task.id << "\n";
        cout << "Titulli: " << task.title << "\n";
        cout << "Prioriteti: " << task.priority << "\n";
        cout << "Statusi: " << task.status << "\n";
        cout << "-----------------------\n";
    }
}

// Programi kryesor
int main() {
    const string filename = "tasks.txt";
    vector<Task> tasks = loadTasks(filename);

    int choice;

    do {
        cout << "\n===== TASK MANAGER =====\n";
        cout << "1. Shto detyre\n";
        cout << "2. Shfaq detyrat\n";
        cout << "3. Ruaj detyrat\n";
        cout << "4. Dil nga programi\n";
        cout << "Zgjedhja juaj: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            Task task;

            task.id = tasks.empty() ? 1 : tasks.back().id + 1;

            cin.ignore();

            cout << "Shkruaj titullin: ";
            getline(cin, task.title);

            cout << "Prioriteti (LOW/MEDIUM/HIGH): ";
            cin >> task.priority;

            cout << "Statusi (TODO/DOING/DONE): ";
            cin >> task.status;

            if (!isValidPriority(task.priority) ||
                !isValidStatus(task.status) ||
                task.title.empty()) {
                cout << "Te dhenat nuk jane valide!\n";
                break;
            }

            tasks.push_back(task);
            cout << "Detyra u shtua me sukses!\n";
            break;
        }

        case 2:
            displayTasks(tasks);
            break;

        case 3:
            if (saveTasks(filename, tasks))
                cout << "Detyrat u ruajten me sukses!\n";
            break;

        case 4:
            saveTasks(filename, tasks);
            cout << "Programi u mbyll.\n";
            break;

        default:
            cout << "Zgjedhje e gabuar!\n";
        }

    } while (choice != 4);

    return 0;
}

