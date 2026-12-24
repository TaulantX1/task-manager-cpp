#ifndef STORAGE_HPP
#define STORAGE_HPP

#include "task.hpp"
#include <string>
#include <vector>

bool saveTasks(const std::string& filename, const std::vector<Task>& tasks);
std::vector<Task> loadTasks(const std::string& filename);

#endif