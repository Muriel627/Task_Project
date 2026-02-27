#pragma once
#include <string>
#include <iostream>

namespace Task_Project {
    enum class Priority{LOW, MEDIUM, HIGH};

    [[nodiscard]] constexpr std::string_view priority_to_string(Priority p) noexcept {
        switch (p) {
            case Priority::LOW: return "[BAJA]";
            case Priority::MEDIUM: return "[MEDIA]";
            case Priority::HIGH: return "[ALTA]";
        }
        return "[???]";
    }
    class Task {
    private:
        int id_;
        std::string title_;
        bool completed_ = false;
        Priority priority_;
    public:
        Task(int id, std::string title, Priority priority = Priority::MEDIUM);
        // setters y los getters
        [[nodiscard]]int getId() const noexcept{return id_;}
        [[nodiscard]]const std::string& getName()const noexcept {return title_;}
        [[nodiscard]]bool getCompleted() const noexcept{return completed_;}
        [[nodiscard]]Priority getPriority() const noexcept{return priority_;}

        void setCompleted(bool completed) noexcept{completed_ = completed;}

        friend std::ostream& operator<<(std::ostream& os, const Task& task);

        // metodo de serializacion
        [[nodiscard]]std::string serialize() const;
        static Task deserialize(const std::string& line);
    };
}