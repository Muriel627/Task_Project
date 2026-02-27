//
// Created by Luciana Pastor on 27/02/2026.
//
#include <gtest/gtest.h>
#include "TaskManager.h"
#include <filesystem>
#include <fstream>
#include <sstream>

using namespace Task_Project;

// Fixture: crea un entorno limpio para cada test
class TaskManagerTest : public ::testing::Test {
protected:
    const std::string testFile = "tasks.txt";

    void SetUp() override {
        // Asegurar que no existe el archivo antes de cada test
        std::filesystem::remove(testFile);
    }

    void TearDown() override {
        // Limpiar después de cada test
        std::filesystem::remove(testFile);
        std::filesystem::remove(testFile + ".tmp");
    }

    // Helper: captura lo que se imprime en cout
    std::string captureOutput(std::function<void()> action) {
        std::ostringstream captured;
        auto* oldBuf = std::cout.rdbuf(captured.rdbuf());
        action();
        std::cout.rdbuf(oldBuf);
        return captured.str();
    }
};

TEST_F(TaskManagerTest, StartsEmpty) {
    TaskManager manager;

    std::string output = captureOutput([&]() {
        manager.listTasks();
    });

    EXPECT_NE(output.find("No hay tareas"), std::string::npos);
}

TEST_F(TaskManagerTest, AddTaskIncreasesCount) {
    TaskManager manager;

    manager.addTask("Primera tarea", Priority::HIGH);

    std::string output = captureOutput([&]() {
        manager.listTasks();
    });

    EXPECT_NE(output.find("Primera tarea"), std::string::npos);
    EXPECT_NE(output.find("[ALTA]"), std::string::npos);
}

TEST_F(TaskManagerTest, MarkAsCompletedWorks) {
    TaskManager manager;
    manager.addTask("Tarea test", Priority::LOW);

    std::string output = captureOutput([&]() {
        manager.markAsCompleted(1);
    });

    EXPECT_NE(output.find("completada"), std::string::npos);
}

TEST_F(TaskManagerTest, MarkAsCompletedInvalidId) {
    TaskManager manager;

    std::string output = captureOutput([&]() {
        manager.markAsCompleted(999);
    });

    EXPECT_NE(output.find("no encontrada"), std::string::npos);
}

TEST_F(TaskManagerTest, DeleteTaskRemovesIt) {
    TaskManager manager;
    manager.addTask("Para borrar", Priority::MEDIUM);

    std::string deleteOutput = captureOutput([&]() {
        manager.deleteTask(1);
    });
    EXPECT_NE(deleteOutput.find("eliminada"), std::string::npos);

    std::string listOutput = captureOutput([&]() {
        manager.listTasks();
    });
    EXPECT_NE(listOutput.find("No hay tareas"), std::string::npos);
}

TEST_F(TaskManagerTest, PersistsBetweenInstances) {
    {
        TaskManager manager;
        manager.addTask("Tarea persistente", Priority::HIGH);
        // El destructor guarda al archivo
    }

    {
        TaskManager manager;
        std::string output = captureOutput([&]() {
            manager.listTasks();
        });

        EXPECT_NE(output.find("Tarea persistente"), std::string::npos);
    }
}

TEST_F(TaskManagerTest, SearchByPriorityFiltersCorrectly) {
    TaskManager manager;
    manager.addTask("Baja 1", Priority::LOW);
    manager.addTask("Alta 1", Priority::HIGH);
    manager.addTask("Baja 2", Priority::LOW);

    std::string output = captureOutput([&]() {
        manager.searchByPriority(Priority::LOW);
    });

    EXPECT_NE(output.find("Baja 1"), std::string::npos);
    EXPECT_NE(output.find("Baja 2"), std::string::npos);
    EXPECT_EQ(output.find("Alta 1"), std::string::npos);
}