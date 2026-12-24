#include "task.hpp"
#include <sstream>

bool isValidPriority(const std::string& priority) {
    return priority == "LOW" || priority == "MEDIUM" || priority == "HIGH";
}

bool isValidStatus(const std::string& status) {
    return status == "TODO" || status == "DOING" || status == "DONE";
}

Task createTask(int id, const std::string& title, const std::string& priority) {
    Task t;
    t.id = id;
    t.title = title;
    t.priority = isValidPriority(priority) ? priority : "MEDIUM";
    t.status = "TODO";
    return t;
}

std::string taskToLine(const Task& task) {
    return std::to_string(task.id) + "|" + task.title + "|" + task.priority + "|" + task.status;
}

bool lineToTask(const std::string& line, Task& outTask) {
    std::stringstream ss(line);
    std::string idStr, title, priority, status;

    if (!std::getline(ss, idStr, '|')) return false;
    if (!std::getline(ss, title, '|')) return false;
    if (!std::getline(ss, priority, '|')) return false;
    if (!std::getline(ss, status)) return false;

    if (idStr.empty() || title.empty()) return false;
    if (!isValidPriority(priority) || !isValidStatus(status)) return false;

    try {
        outTask.id = std::stoi(idStr);
    } catch (...) {
        return false;
    }

    outTask.title = title;
    outTask.priority = priority;
    outTask.status = status;
    return true;
}