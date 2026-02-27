#pragma once
#include "Task.h"
#include <vector>

namespace Task_Project {
    class TaskManager {
    private:
        std::vector<Task> tasks_;
        const std::string filename_ = "tasks.txt";
        int nextId_ = 1;

        void loadFromFile();
        void saveToFile();
    public:
        TaskManager();
        ~TaskManager();
        TaskManager(const TaskManager&) = delete;
        TaskManager& operator = (const TaskManager&) = delete;
        void addTask(const std::string& title, Priority p);
        void listTasks() const;
        void markAsCompleted(int id);
        void deleteTask(int id);
        void searchByPriority(Priority p) const;
    };
}