
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

// Struktura e detyres
struct Task {
    int id;
    string title;
    string priority;
    string status;
};

// Funksioni per ruajtjen e detyrave
bool saveTasks(const string& filename,
    const vector<Task>& tasks) {

    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Gabim gjate hapjes se skedarit!\n";
        return false;
    }

    for (const Task& task : tasks) {

        file << task.id << "|"
            << task.title << "|"
            << task.priority << "|"
            << task.status << endl;
    }

    file.close();

    return true;
}

// Funksioni per leximin e detyrave
vector<Task> loadTasks(const string& filename) {

    vector<Task> tasks;
    ifstream file(filename);

    // Nese skedari nuk ekziston
    if (!file.is_open()) {
        return tasks;
    }

    string line;

    while (getline(file, line)) {

        stringstream ss(line);

        string id, title, priority, status;

        if (getline(ss, id, '|') &&
            getline(ss, title, '|') &&
            getline(ss, priority, '|') &&
            getline(ss, status)) {

            try {
                Task task;

                task.id = stoi(id);
                task.title = title;
                task.priority = priority;
                task.status = status;

                tasks.push_back(task);
            }
            catch (...) {
                continue;
            }
        }
    }

    file.close();

    return tasks;
}

// Shfaqja e detyrave
void displayTasks(const vector<Task>& tasks) {

    cout << "\n===== LISTA E DETYRAVE =====\n";

    if (tasks.empty()) {
        cout << "Nuk ka detyra ne skedar.\n";
        return;
    }

    for (const Task& task : tasks) {

        cout << "\nID: " << task.id;
        cout << "\nTitulli: " << task.title;
        cout << "\nPrioriteti: " << task.priority;
        cout << "\nStatusi: " << task.status;

        cout << "\n--------------------------\n";
    }
}

// Programi kryesor
int main() {

    string filename = "tasks.txt";

    vector<Task> tasks = loadTasks(filename);

    int choice;

    do {

        cout << "\n============================\n";
        cout << "        STORAGE\n";
        cout << "============================\n";

        cout << "1. Shfaq detyrat\n";
        cout << "2. Shto detyre\n";
        cout << "3. Ruaj detyrat ne skedar\n";
        cout << "4. Lexo detyrat nga skedari\n";
        cout << "0. Dil nga programi\n";

        cout << "\nZgjedh opsionin: ";
        cin >> choice;
        cin.ignore(10000, '\n');

        switch (choice) {

        case 1:
            displayTasks(tasks);
            break;

        case 2: {

            Task task;

            task.id = tasks.empty() ? 1 : tasks.back().id + 1;

            cout << "Titulli: ";
            getline(cin, task.title);

            cout << "Prioriteti (LOW/MEDIUM/HIGH): ";
            getline(cin, task.priority);

            cout << "Statusi (TODO/IN_PROGRESS/DONE): ";
            getline(cin, task.status);

            if (task.title.empty() ||
                task.title.find('|') != string::npos) {
                cout << "Titull i pavlefshem!\n";
                break;
            }

            tasks.push_back(task);

            cout << "Detyra u shtua me sukses!\n";

            break;
        }

        case 3:

            if (saveTasks(filename, tasks)) {
                cout << "Detyrat u ruajten me sukses!\n";
            }

            break;

        case 4:

            tasks = loadTasks(filename);

            cout << "Detyrat u lexuan nga skedari!\n";

            displayTasks(tasks);

            break;

        case 0:

            saveTasks(filename, tasks);

            cout << "Programi u mbyll!\n";

            break;

        default:

            cout << "Zgjedhje e gabuar!\n";
        }

    } while (choice != 0);

    return 0;
}