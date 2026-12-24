#ifndef FILTER_HPP
#define FILTER_HPP

#include "task.hpp"
#include <string>
#include <vector>

std::vector<Task> filterByStatus(const std::vector<Task>& tasks, const std::string& status);
std::vector<Task> filterByPriority(const std::vector<Task>& tasks, const std::string& priority);

void sortById(std::vector<Task>& tasks, bool ascending = true);
void sortByPriority(std::vector<Task>& tasks, bool highFirst = true);

#endif