#include "task.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include "colors.h"

std::string getFilePath() {
    const char* home = std::getenv("HOME");
    if (home == nullptr) return "tasks.txt";
    return std::string(home) + "/Documents/.todo_tasks.txt";
}

void displayTasks(const std::vector<Task>& taskList) {
    if (taskList.empty()) {
        std::cout << Color::YELLOW << "Task list is empty." << Color::RESET << std::endl;
        return;
    }

    std::cout << "\n" << Color::BOLD << Color::BLUE << "=== CURRENT TASKS ===" << Color::RESET << "\n";
    for (size_t i = 0; i < taskList.size(); ++i) {
        std::string priorityColor = Color::GREEN;
        if (taskList[i].priority == 1) priorityColor = Color::RED;
        else if (taskList[i].priority == 2) priorityColor = Color::YELLOW;
        else if (taskList[i].priority == 3) priorityColor = Color::CYAN;

        std::string checkbox = taskList[i].isCompleted ? "[X]" : "[ ]";
        std::string nameColor = taskList[i].isCompleted ? Color::WHITE : Color::BOLD;

        std::cout << Color::MAGENTA << (i + 1) << ". " << Color::RESET 
                  << checkbox << " " << nameColor << taskList[i].name << Color::RESET << "\n";
        
        if (!taskList[i].isCompleted) {
             std::cout << "   Due: " << taskList[i].date 
                  << " | Priority: " << priorityColor << taskList[i].priority << Color::RESET << '\n';
             std::cout << "   Desc: " << Color::WHITE << taskList[i].description << Color::RESET << "\n\n";
        } else {
             std::cout << "   " << Color::WHITE << "(Completed)" << Color::RESET << "\n\n";
        }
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
                << std::to_string(task.priority) << "|"
                << (task.isCompleted ? "1" : "0") << "\n";
    }

    outFile.close();
    std::cout << Color::GREEN << "Tasks saved to " << getFilePath() << "!" << Color::RESET << std::endl;
}

void loadTasks(std::vector<Task>& taskList) {
    std::ifstream inFile(getFilePath());

    if (!inFile) {
        return;
    }
    
    std::string line;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string name, desc, date, priorityStr, doneStr;

        std::getline(ss, name, '|');
        std::getline(ss, desc, '|');
        std::getline(ss, date, '|');
        std::getline(ss, priorityStr, '|');
        std::getline(ss, doneStr, '|');

        if (!name.empty()) {
            int priority = std::stoi(priorityStr);
            bool isDone = (doneStr == "1");
            taskList.push_back({name, desc, date, priority, isDone});
        }
    }
    inFile.close();
}