//
// Created by Luciana Pastor on 25/02/2026.
//

#include "Task.h"
#include <sstream>
#include <vector>
#include <utility>
namespace Task_Project {
    Task::Task(int id, std::string title, Priority priority) : id_(id), title_(std::move(title)), priority_(priority) {}

    std::ostream& operator<<(std::ostream& os, const Task& task) {
        os << (task.completed_? "[X]":"[]")
        <<"#"<<task.id_<< " "<<task.title_<<" "<<priority_to_string(task.priority_);
        return os;
    }
    std::string Task::serialize() const {
        std::ostringstream oss;
        oss<<id_<<'|'<<title_<<'|'<<completed_<<'|'<<static_cast<int>(priority_);
        return oss.str();
    }
    Task Task::deserialize(const std::string& line) {
        std::stringstream ss(line);
        std::string item;
        std::vector<std::string> tokens;
        while (std::getline(ss, item, '|')) tokens.push_back(item);
        if (tokens.size()<4) {
            throw std::runtime_error("Formato invalido en linea: "+line);
        }
        Task t(std::stoi(tokens[0]), tokens[1], static_cast<Priority>(std::stoi(tokens[3])));
        t.setCompleted(tokens[2]=="1");
        return t;
    }
}