//
// Created by Luciana Pastor on 27/02/2026.
//

#include "MenuHandler.h"
#include <iostream>
#include <limits>

namespace Task_Project {
    void MenuHandler::show_menu() const {
        std::cout<<"---TASK MANAGER---"<<std::endl;
        std::cout<<"1. Listar tareas"<<std::endl;
        std::cout<<"2. Anadir tarea"<<std::endl;
        std::cout<<"3. Completar tarea"<<std::endl;
        std::cout<<"4. Eliminar tarea"<<std::endl;
        std::cout<<"5. Buscar por prioridad"<<std::endl;
        std::cout<<"6. Salir"<<std::endl;
        std::cout<<"Opcion: ";
    }

    int MenuHandler::read_choice() const {
        int choice;
        std::cin>>choice;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return -1;
        }
        return choice;
    }

    void MenuHandler::handle_add_task() {
        std::string title;
        int prio_choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout<<"Titulo: ";
        std::getline(std::cin, title);
        if (title.empty()) {
            std::cout<<"El titulo no puede estar vacio."<<std::endl;
            return;
        }
        std::cout<<"Prioridad (1=Baja, 2=Media, 3=Alta): ";
        std::cin>>prio_choice;
        if (std::cin.fail() or prio_choice < 1 or prio_choice > 3) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout<<"Prioridad invalida. Se asignara MEDIA."<<std::endl;
            prio_choice = 2;
        }

        auto priority = static_cast<Priority>(prio_choice-1);
        manager_.addTask(title, priority);
    }

    void MenuHandler::handle_complete_task() {
        int id;
        std::cout<<"ID de tarea: ";
        std::cin>>id;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout<<"ID invalido."<<std::endl;
            return;
        }
        manager_.markAsCompleted(id);
    }

    void MenuHandler::handle_delete_task() {
        int id;
        std::cout<<"ID de tarea: ";
        std::cin>>id;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout<<"ID invalido."<<std::endl;
            return;
        }
        manager_.deleteTask(id);
    }

    void MenuHandler::handle_search_by_priority() {
        int prio_choice;
        std::cout<<"Prioridad (1=Baja, 2=Media, 3=Alta): ";
        std::cin>>prio_choice;
        if (std::cin.fail() or prio_choice < 1 or prio_choice > 3) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout<<"Prioridad invalida."<<std::endl;
            return;
        }
        manager_.searchByPriority(static_cast<Priority>(prio_choice-1));
    }

    void MenuHandler::run() {
        while (true) {
            show_menu();
            int choice = read_choice();

            switch (choice) {
                case 1: manager_.listTasks(); break;
                case 2: handle_add_task(); break;
                case 3: handle_complete_task(); break;
                case 4: handle_delete_task(); break;
                case 5: handle_search_by_priority(); break;
                case 6:
                    std::cout<<"Hasta luego!"<<std::endl;
                    return;
                default:
                    std::cout<<"Opcion invalida."<<std::endl; break;
            }
        }
    }
}
