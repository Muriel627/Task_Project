//
// Created by Luciana Pastor on 25/02/2026.
//

#include <iostream>
#include "TaskManager.h"

int main() {
    Task_Project::TaskManager manager;
    int choice;

    while (true) {
        std::cout<<"---TASK MANAGER---"<<std::endl;
        std::cout<<"1. Listar Tareas"<<std::endl;
        std::cout<<"2. Anadir Tarea"<<std::endl;
        std::cout<<"3. Completar Tarea"<<std::endl;
        std::cout<<"4. Salir"<<std::endl;
        std::cout<<"Opcion: ";
        std::cin>>choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout<<"Entrada invalida. Ingrese un numero."<<std::endl;
            continue;
        }
        if (choice == 4)break;
        switch (choice) {
            case 1: manager.listTasks();
                break;
            case 2: {
                std::string title;
                std::cout<<"Titulo: ";
                std::cin.ignore();
                std::getline(std::cin,title);
                manager.addTask(title, Task_Project::Priority::MEDIUM);
                break;

            }
            case 3: {
                int id;
                std::cout<<"ID de tarea: ";
                std::cin>>id;
                manager.markAsCompleted(id);
                break;
            }
        }
    }
    return 0;
}