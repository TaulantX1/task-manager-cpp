#ifndef TASK_HPP
#define TASK_HPP

#include <string>

struct Task {
    int id;
    std::string title;
    std::string priority; // LOW, MEDIUM, HIGH
    std::string status;   // TODO, DOING, DONE
};

bool isValidPriority(const std::string& priority);
bool isValidStatus(const std::string& status);
Task createTask(int id, const std::string& title, const std::string& priority);

std::string taskToLine(const Task& task);
bool lineToTask(const std::string& line, Task& outTask);

#endif