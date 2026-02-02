#include "task.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>

std::string getFilePath() {
    const char* home = std::getenv("HOME");
    if (home == nullptr) return "tasks.txt";
    return std::string(home) + "/Documents/.todo_tasks.txt";
}

void displayTasks(const std::vector<Task>& taskList) {
    if (taskList.empty()) {
        std::cout << "Task list is empty" << std::endl;
        return;
    }

    for (size_t i = 0; i < taskList.size(); ++i) {
        std::cout << i + 1 << ". [" << taskList[i].name << "]" << '\n';
        std::cout << "   Due: " << taskList[i].date << " | Priority: " << taskList[i].priority << '\n';
        std::cout << "   Desc: " << taskList[i].description << "\n\n";
    }
}

bool validateTask(const std::vector<Task>& taskList, const std::size_t& taskId) {
    if (taskId >= taskList.size()) {
        std::cout << "Invalid choice" << std::endl;
        return false;
    }
    return true;
}


void addTask(std::vector<Task>& taskList, const std::string& name, const std::string& desc, const std::string& date, int priority) {
    taskList.push_back({name, desc, date, priority});
}

void updateTask(Task& target, const std::string& name, const std::string& desc, const std::string& date, int priority) {
    if (!name.empty()) target.name = name;
    if (!desc.empty()) target.description = desc;
    if (!date.empty()) target.date = date;
    if (priority != -1) target.priority = priority;
}

void saveTask(const std::vector<Task>& taskList) {
    std::ofstream outFile(getFilePath());

    if (!outFile) {
        std::cerr << "Error: Could not open file for writing!" << std::endl;
        return;
    }

    for (const auto& task : taskList) {
        outFile << task.name << "|" 
                << task.description << "|" 
                << task.date << "|" 
                << std::to_string(task.priority) << "\n";
    }

    outFile.close();
    std::cout << "Tasks saved to tasks.txt!" << std::endl;
}

void loadTasks(std::vector<Task>& taskList) {
    std::ifstream inFile(getFilePath());

    if (!inFile) {
        return;
    }
    
    std::string line;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string name, desc, date, priorityStr;

        std::getline(ss, name, '|');
        std::getline(ss, desc, '|');
        std::getline(ss, date, '|');
        std::getline(ss, priorityStr, '|');

        if (!name.empty()) {
            int priority = std::stoi(priorityStr);
            taskList.push_back({name, desc, date, priority});
        }
    }
    inFile.close();
}