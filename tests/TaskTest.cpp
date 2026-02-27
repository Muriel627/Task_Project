//
// Created by Luciana Pastor on 27/02/2026.
//
#include <gtest/gtest.h>
#include "Task.h"
#include <sstream>

using namespace Task_Project;

TEST(TaskTest, ConstructorSetsValuesCorrectly) {
    Task task(1, "Comprar leche", Priority::HIGH);

    EXPECT_EQ(task.getId(), 1);
    EXPECT_EQ(task.getName(), "Comprar leche");
    EXPECT_EQ(task.getPriority(), Priority::HIGH);
    EXPECT_FALSE(task.getCompleted());
}

TEST(TaskTest, DefaultPriorityIsMedium) {
    Task task(1, "Tarea default");

    EXPECT_EQ(task.getPriority(), Priority::MEDIUM);
}
TEST(TaskTest, SetCompletedChangesState) {
    Task task(1, "Test");

    task.setCompleted(true);
    EXPECT_TRUE(task.getCompleted());

    task.setCompleted(false);
    EXPECT_FALSE(task.getCompleted());
}


TEST(TaskTest, SerializeProducesCorrectFormat) {
    Task task(5, "Estudiar C++", Priority::HIGH);
    task.setCompleted(true);

    std::string result = task.serialize();

    EXPECT_EQ(result, "5|Estudiar C++|1|2");
}

TEST(TaskTest, DeserializeReconstructsTask) {
    std::string line = "3|Leer libro|0|1";
    Task task = Task::deserialize(line);

    EXPECT_EQ(task.getId(), 3);
    EXPECT_EQ(task.getName(), "Leer libro");
    EXPECT_FALSE(task.getCompleted());
    EXPECT_EQ(task.getPriority(), Priority::MEDIUM);
}

TEST(TaskTest, SerializeDeserializeRoundTrip) {
    Task original(7, "Hacer ejercicio", Priority::LOW);
    original.setCompleted(true);

    Task restored = Task::deserialize(original.serialize());

    EXPECT_EQ(restored.getId(), original.getId());
    EXPECT_EQ(restored.getName(), original.getName());
    EXPECT_EQ(restored.getCompleted(), original.getCompleted());
    EXPECT_EQ(restored.getPriority(), original.getPriority());
}

TEST(TaskTest, DeserializeInvalidLineThrows) {
    std::string badLine = "solo|dos";

    EXPECT_THROW(Task::deserialize(badLine), std::runtime_error);
}


TEST(TaskTest, OutputOperatorPendingTask) {
    Task task(1, "Mi tarea", Priority::LOW);
    std::ostringstream oss;

    oss << task;

    EXPECT_EQ(oss.str(), "[]#1 Mi tarea [BAJA]");
}

TEST(TaskTest, OutputOperatorCompletedTask) {
    Task task(2, "Otra tarea", Priority::HIGH);
    task.setCompleted(true);
    std::ostringstream oss;

    oss << task;

    EXPECT_EQ(oss.str(), "[X]#2 Otra tarea [ALTA]");
}


TEST(PriorityTest, AllPrioritiesHaveLabels) {
    EXPECT_EQ(priority_to_string(Priority::LOW), "[BAJA]");
    EXPECT_EQ(priority_to_string(Priority::MEDIUM), "[MEDIA]");
    EXPECT_EQ(priority_to_string(Priority::HIGH), "[ALTA]");
}