//
// Created by Luciana Pastor on 25/02/2026.
//

#include "TaskManager.h"
#include <fstream>
#include <algorithm>
#include <filesystem>
#include <iostream>

namespace Task_Project {
    TaskManager::TaskManager() {
        loadFromFile();
    }
    TaskManager::~TaskManager() {
        saveToFile();
    }
    void TaskManager::addTask(const std::string& title, Priority p) {
        tasks_.emplace_back(nextId_++, title, p);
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
        const std::string temp_file = filename_ + ".tmp";
        std::ofstream file(temp_file);
        if (!file.is_open()) {
            std::cerr<<"Error: no se pudo abrir "<<temp_file<<" para ."<<std::endl;
            return;
        }
        for ( const auto& task : tasks_) {
            file<<task.serialize()<<std::endl;
        }
        file.close();
        if (file.fail()) {
            std::cerr<<"Error: fallo al escribir en "<<temp_file<<std::endl;
            std::filesystem::remove(temp_file);
            return;
        }
        try {
            std::filesystem::rename(temp_file, filename_);
        }
        catch (const std::filesystem::filesystem_error& e) {
            std::cerr<<"Error al guardar archivo: "<<e.what()<<std::endl;
        }
    }
    void TaskManager::loadFromFile() {
        std::ifstream file(filename_);
        if (!file.is_open()) {
            return;
        }
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            try {
                tasks_.push_back(Task::deserialize(line));
                if (tasks_.back().getId()>=nextId_) {
                    nextId_ = tasks_.back().getId()+1;
                }
            } catch (const std::exception& e) {
                std::cerr<<"Error al cargar la tarea: "<<e.what()<<std::endl;
            }
        }
    }

    void TaskManager::markAsCompleted(int id) {
        for (auto& task : tasks_) {
            if (task.getId()==id) {
                task.setCompleted(true);
                std::cout<<"Tarea #"<<id<<" completada"<<std::endl;
                return;
            }
        }
        std::cout<<"Tarea con ID "<<id<<" no encontrada"<<std::endl;
    }

    void TaskManager::deleteTask(int id) {
        auto it = std::remove_if(tasks_.begin(), tasks_.end(), [id](const Task& t) {return t.getId()==id;});
        if (it!=tasks_.end()) {
            tasks_.erase(it, tasks_.end());
            std::cout<<"Tarea #"<<id<<" eliminada"<<std::endl;
        }
        else {
            std::cout<<"Tarea con ID "<<id<<" no encontrada"<<std::endl;
        }
    }

    void TaskManager::searchByPriority(Priority p) const {
        bool found = false;
        for (const auto& task : tasks_) {
            if (task.getPriority()==p) {
                std::cout<<task<<std::endl;
                found=true;
            }
        }
        if (!found) {
            std::cout<<"No hay tareas con esa prioridad."<<std::endl;
        }
    }
}
