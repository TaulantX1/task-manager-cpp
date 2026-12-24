
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include <filesystem>

using namespace std;

// STRUKTURA E DETYRES
struct Task {
    int id;
    string title;
    string priority;
    string status;
};

// VALIDIMI I PRIORITETIT
bool isValidPriority(const string& priority) {
    return priority == "LOW" ||
           priority == "MEDIUM" ||
           priority == "HIGH";
}

// VALIDIMI I STATUSIT
bool isValidStatus(const string& status) {
    return status == "TODO" ||
           status == "DOING" ||
           status == "DONE";
}

// RUAJTJA E DETYRAVE
bool saveTasks(const string& filename,
               const vector<Task>& tasks) {
    ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    for (const Task& task : tasks) {
        file << task.id << "|"
             << task.title << "|"
             << task.priority << "|"
             << task.status << '\n';

        if (!file.good()) {
            return false;
        }
    }

    file.close();
    return !file.fail();
}

// NGARKIMI I DETYRAVE
vector<Task> loadTasks(const string& filename) {
    vector<Task> tasks;
    ifstream file(filename);

    if (!file.is_open()) {
        return tasks;
    }

    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string idText, extra;
        Task task{};

        if (!getline(ss, idText, '|') ||
            !getline(ss, task.title, '|') ||
            !getline(ss, task.priority, '|') ||
            !getline(ss, task.status)) {
            continue;
        }

        if (getline(ss, extra)) {
            continue;
        }

        try {
            size_t position = 0;
            task.id = stoi(idText, &position);

            if (position != idText.size() || task.id <= 0)
                continue;
        }
        catch (...) {
            continue;
        }

        if (!isValidPriority(task.priority) ||
            !isValidStatus(task.status)) {
            continue;
        }

        tasks.push_back(task);
    }

    return tasks;
}

// SHFAQJA E DETYRAVE
void displayTasks(const vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "\nNuk ka detyra!\n";
        return;
    }

    cout << "\n===== LISTA E DETYRAVE =====\n";

    for (const Task& task : tasks) {
        cout << "\nID: " << task.id
             << "\nTitulli: " << task.title
             << "\nPrioriteti: " << task.priority
             << "\nStatusi: " << task.status
             << "\n-------------------------\n";
    }
}

// SHTIMI I DETYRES
void addTask(vector<Task>& tasks) {
    Task task{};

    int maxId = 0;
    for (const Task& existing : tasks) {
        if (existing.id > maxId)
            maxId = existing.id;
    }

    task.id = maxId + 1;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Titulli i detyres: ";
    getline(cin, task.title);

    if (task.title.empty() || task.title.find('|') != string::npos) {
        cout << "Titulli nuk eshte valid!\n";
        return;
    }

    cout << "Prioriteti (LOW/MEDIUM/HIGH): ";
    cin >> task.priority;

    if (!isValidPriority(task.priority)) {
        cout << "Prioritet i pavlefshem!\n";
        return;
    }

    cout << "Statusi (TODO/DOING/DONE): ";
    cin >> task.status;

    if (!isValidStatus(task.status)) {
        cout << "Status i pavlefshem!\n";
        return;
    }

    tasks.push_back(task);
    cout << "Detyra u shtua me sukses!\n";
}

// PROGRAMI KRYESOR
int main() {
    const string filename = "data/tasks.txt";

    filesystem::create_directories("data");

    vector<Task> tasks = loadTasks(filename);

    int choice;

    do {
        cout << "\n========== TASK MANAGER ==========\n";
        cout << "1. Shto detyre\n";
        cout << "2. Shfaq detyrat\n";
        cout << "3. Ruaj detyrat\n";
        cout << "4. Dil nga programi\n";
        cout << "Zgjedhja: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ju lutem shkruani nje numer!\n";
            continue;
        }

        switch (choice) {
        case 1:
            addTask(tasks);
            break;

        case 2:
            displayTasks(tasks);
            break;

        case 3:
            if (saveTasks(filename, tasks))
                cout << "Detyrat u ruajten me sukses!\n";
            else
                cout << "Gabim gjate ruajtjes!\n";
            break;

        case 4:
            if (saveTasks(filename, tasks))
                cout << "Detyrat u ruajten. Programi u mbyll.\n";
            else
                cout << "Gabim gjate ruajtjes!\n";
            break;

        default:
            cout << "Zgjedhje e gabuar!\n";
        }

    } while (choice != 4);

    return 0;
}
