#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include "task.h"
#include "colors.h"

int main() {
    std::vector<Task> tasks;

    loadTasks(tasks);

    std::string userInput;

    std::string taskName;
    std::string description;
    std::string date;
    int priority;

    std::size_t taskId;

    std::cout << Color::BOLD << Color::BLUE << "--- TODO LIST TOOL ---" << Color::RESET << std::endl;
    std::cout << "Commands: " << Color::CYAN << "add (a), list (l), edit (e), complete (c), delete (d), exit" << Color::RESET << std::endl;

    while (true) {
        std::cout << Color::BOLD << Color::GREEN << "> " << Color::RESET;
        std::getline(std::cin, userInput);

        if (userInput == "exit") {
            break;
        } 
        else if (userInput == "add" || userInput == "a") {
            std::cout << "Task Name: ";
            std::getline(std::cin, taskName);
            
            std::cout << "Task Description: ";
            std::getline(std::cin, description);

            std::cout << "Due date: ";
            std::getline(std::cin, date);

            std::cout << "Priority Level: ";
            std::string priorityInput;
            std::getline(std::cin, priorityInput);

            int priorityVal = 3;
            try {
                if (!priorityInput.empty()) {
                    priorityVal = std::stoi(priorityInput);
                }
            } catch (...) {
                priorityVal = 3;
            }

            addTask(tasks, taskName, description, date, priorityVal);
            saveTask(tasks);
        } 
        else if (userInput == "list" || userInput == "l") {
            displayTasks(tasks);
        } 
        else if (userInput == "edit" || userInput == "e") {
            if (tasks.empty()) { std::cout << Color::YELLOW << "Nothing to edit.\n" << Color::RESET; continue; }
            displayTasks(tasks);

            std::cout << "ID of element to edit? ";
            std::string idInput;
            std::getline(std::cin, idInput);
            
            try {
                taskId = std::stoul(idInput);
            } catch (...) {
                std::cout << Color::RED << "Invalid ID format.\n" << Color::RESET;
                continue;
            }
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

            std::cout << Color::GREEN << "Task updated via updateTask function!" << Color::RESET << "\n";
        } else if (userInput == "delete" || userInput == "d") {
            if (tasks.size() == 0) {
                std::cout << Color::YELLOW << "Nothing to delete" << Color::RESET << std::endl;
                continue;
            }
            displayTasks(tasks);
            
            std::cout << "ID of element to delete: ";
            std::string idInput;
            std::getline(std::cin, idInput);
            
            try {
                taskId = std::stoul(idInput);
            } catch (...) {
                std::cout << Color::RED << "Invalid ID format.\n" << Color::RESET;
                continue;
            }
            taskId--;

            if (!validateTask(tasks, taskId)) { continue; }

            tasks.erase(tasks.begin() + taskId);
            saveTask(tasks);

            std::cout << Color::GREEN << "Task deleted successfully" << Color::RESET << std::endl;
        } else if (userInput == "complete" || userInput == "c") {
             if (tasks.empty()) { std::cout << Color::YELLOW << "Nothing to complete.\n" << Color::RESET; continue; }
            displayTasks(tasks);

            std::cout << "ID of task to complete: ";
            std::string idInput;
            std::getline(std::cin, idInput);
            
            try {
                taskId = std::stoul(idInput);
            } catch (...) {
                std::cout << Color::RED << "Invalid ID format.\n" << Color::RESET;
                continue;
            }
            taskId--;

            if (!validateTask(tasks, taskId)) { continue; }

            tasks[taskId].isCompleted = true;
            saveTask(tasks);

            std::cout << Color::GREEN << "Task marked as completed!" << Color::RESET << std::endl;
        }
        else {
            std::cout << Color::RED << "Unknown command." << Color::RESET << std::endl;
        }
    }

    std::cout << "Goodbye!" << std::endl;
    return 0;
}