#include "filter.hpp"
#include <algorithm>

namespace {
int priorityRank(const std::string& priority) {
    if (priority == "HIGH") return 3;
    if (priority == "MEDIUM") return 2;
    if (priority == "LOW") return 1;
    return 0;
}
} // namespace

std::vector<Task> filterByStatus(const std::vector<Task>& tasks, const std::string& status) {
    std::vector<Task> result;
    for (const Task& task : tasks) {
        if (task.status == status) {
            result.push_back(task);
        }
    }
    return result;
}

std::vector<Task> filterByPriority(const std::vector<Task>& tasks, const std::string& priority) {
    std::vector<Task> result;
    for (const Task& task : tasks) {
        if (task.priority == priority) {
            result.push_back(task);
        }
    }
    return result;
}

void sortById(std::vector<Task>& tasks, bool ascending) {
    std::sort(tasks.begin(), tasks.end(), [ascending](const Task& a, const Task& b) {
        return ascending ? (a.id < b.id) : (a.id > b.id);
    });
}

void sortByPriority(std::vector<Task>& tasks, bool highFirst) {
    std::sort(tasks.begin(), tasks.end(), [highFirst](const Task& a, const Task& b) {
        int ra = priorityRank(a.priority);
        int rb = priorityRank(b.priority);
        if (ra != rb) {
            return highFirst ? (ra > rb) : (ra < rb);
        }
        return a.id < b.id;
    });
}