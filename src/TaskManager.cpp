//
// Created by Luciana Pastor on 25/02/2026.
//

#include "TaskManager.h"
#include <fstream>
#include <algorithm>

namespace Task_Project {
    TaskManager::TaskManager() {
        loadFromFile();
    }
    TaskManager::~TaskManager() {
        saveToFile();
    }
    void TaskManager::addTask(const std::string& title, Priority p) {
        tasks_.emplace_back(nextId++, title, p);
        std::cout<<"Tarea anadida con exito."<<std::endl;
    }
    void TaskManager::listTasks() const {
        if (tasks_.empty()) {
            std::cout<<"No hay tareas pendientes"<<std::endl;
            return;
        }
        for (const auto& task : tasks_) {
            std::cout<<task<<std::endl;
        }
    }
    void TaskManager::saveToFile() {
        std::ofstream file(filename);
        for ( const auto& task : tasks_) {
            file<<task.serialize()<<std::endl;
        }
    }
    void TaskManager::loadFromFile() {
        std::ifstream file(filename);
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            tasks_.push_back(Task::deserialize(line));
            if (tasks_.back().getId()>= nextId) nextId = tasks_.back().getId()+1;
        }
    }

}
