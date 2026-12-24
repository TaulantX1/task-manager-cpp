#include "storage.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>

bool saveTasks(const std::string& filename, const std::vector<Task>& tasks) {
    std::filesystem::path filePath(filename);
    if (filePath.has_parent_path()) {
        std::filesystem::create_directories(filePath.parent_path());
    }

    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    for (const Task& task : tasks) {
        if (task.id <= 0 ||
            task.title.empty() ||
            task.title.find('|') != std::string::npos ||
            !isValidPriority(task.priority) ||
            !isValidStatus(task.status)) {
            return false;
        }

        file << taskToLine(task) << '\n';
        if (!file.good()) {
            return false;
        }
    }

    file.close();
    return !file.fail();
}

std::vector<Task> loadTasks(const std::string& filename) {
    std::vector<Task> tasks;
    std::ifstream file(filename);
    if (!file.is_open()) {
        return tasks;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string firstFour, extra;
        Task task{};

        if (!lineToTask(line, task) || task.id <= 0) {
            continue;
        }

        // Siguron qe te mos kete me shume se 4 fusha te ndara me '|'
        int pipeCount = 0;
        for (char ch : line) {
            if (ch == '|') {
                ++pipeCount;
            }
        }
        if (pipeCount != 3) {
            continue;
        }

        tasks.push_back(task);
    }

    return tasks;
}