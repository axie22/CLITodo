#ifndef TASK_H
#define TASK_H

#include <string>
#include <vector>

struct Task {
    std::string name;
    std::string description;
    std::string date;
    int priority;
    bool isCompleted = false;
};

void displayTasks(const std::vector<Task>& taskList);
bool validateTask(const std::vector<Task>& taskList, const std::size_t& taskId);
void addTask(std::vector<Task>& taskList, const std::string& name, const std::string& desc, const std::string& date, int priority);
void updateTask(Task& target, const std::string& name, const std::string& desc, const std::string& date, int priority);
void saveTask(const std::vector<Task>& taskList);
void loadTasks(std::vector<Task>& taskList);

#endif