#pragma once
#include <string>
#include <iostream>

namespace Task_Project {
    enum class Priority{LOW, MEDIUM, HIGH};

    class Task {
    private:
        int id_;
        std::string title_;
        bool completed_ = false;
        Priority priority_;
    public:
        Task(int id, std::string title, Priority priority = Priority::MEDIUM);
        // setters y los getters
        int getId() const{return id_;}
        std::string getName()const {return title_;}
        bool getCompleted() const {return completed_;}
        Priority getPriority() const {return priority_;}

        void setCompleted(bool completed){completed_ = completed;}

        friend std::ostream& operator<<(std::ostream& os, const Task& task);

        // metodo de serializacion
        std::string serialize() const;
        static Task deserialize(const std::string& line);
    };
}