//
// Created by Luciana Pastor on 27/02/2026.
//

#pragma once
#include "TaskManager.h"

namespace Task_Project {
    class MenuHandler {
    private:
        TaskManager manager_;

        void show_menu() const;
        int read_choice() const;

        void handle_add_task() ;
        void handle_complete_task() ;
        void handle_delete_task() ;
        void handle_search_by_priority() ;
    public:
        void run();
    };
}