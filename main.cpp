#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>

struct Task {
    std::string name;
    std::string description;
    std::string date;
    int priority;
};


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

void saveTask(std::vector<Task>& taskList) {
    std::ofstream outFile("tasks.txt");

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
    std::ifstream inFile("tasks.txt");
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

int main() {
    std::vector<Task> tasks;

    loadTasks(tasks);

    std::string userInput;

    std::string taskName;
    std::string description;
    std::string date;
    int priority;

    std::size_t taskId;

    std::cout << "--- TODO LIST TOOL ---" << std::endl;
    std::cout << "Commands: add, list, edit, exit" << std::endl;

    while (true) {
        std::cout << "> ";
        std::getline(std::cin, userInput);

        if (userInput == "exit") {
            break;
        } 
        else if (userInput == "add") {
            std::cout << "Task Name: ";
            std::getline(std::cin, taskName);
            
            std::cout << "Task Description: ";
            std::getline(std::cin, description);

            std::cout << "Due date: ";
            std::getline(std::cin, date);

            std::cout << "Priority Level: ";
            std::cin >> priority;
            std::cin.ignore(1000, '\n');

            addTask(tasks, taskName, description, date, priority);
            saveTask(tasks);
        } 
        else if (userInput == "list") {
            displayTasks(tasks);
        } 
        else if (userInput == "edit") {
            if (tasks.empty()) { std::cout << "Nothing to edit.\n"; continue; }
            displayTasks(tasks);

            std::cout << "ID of element to edit? ";
            std::cin >> taskId;
            std::cin.ignore(1000, '\n');
            taskId--;

            if (!validateTask(tasks, taskId)) { continue; }

            std::cout << "New name [Enter to skip]: ";
            std::string newName;
            std::getline(std::cin, newName);

            std::cout << "New description [Enter to skip]: ";
            std::string newDesc;
            std::getline(std::cin, newDesc);

            std::cout << "New date [Enter to skip]: ";
            std::string newDate;
            std::getline(std::cin, newDate);

            std::cout << "New priority [0 to skip]: ";
            std::string priorityInput;
            std::getline(std::cin, priorityInput);

            int newPriority = 0;
            if (!priorityInput.empty()) {
                try {
                    newPriority = std::stoi(priorityInput);
                } catch (...) {
                    newPriority = 0;
                }
            }

            Task& target = tasks[taskId];

            updateTask(target, newName, newDesc, newDate, (newPriority == 0 ? -1 : newPriority));
            saveTask(tasks);

            std::cout << "Task updated via updateTask function!\n";
        } else if (userInput == "delete") {
            if (tasks.size() == 0) {
                std::cout << "Nothing to delete" << std::endl;
                continue;
            }
            displayTasks(tasks);
            
            std::cout << "ID of element to delete: ";
            std::cin >> taskId;
            std::cin.ignore(1000, '\n');
            taskId--;

            if (!validateTask(tasks, taskId)) { continue; }

            tasks.erase(tasks.begin() + taskId);
            saveTask(tasks);

            std::cout << "Task deleted successfully" << std::endl;
        }
        else {
            std::cout << "Unknown command." << std::endl;
        }
    }

    std::cout << "Goodbye!" << std::endl;
    return 0;
}