![CI](https://github.com/Muriel627/Task_Project/actions/workflows/ci.yml/badge.svg)
# 📋 Task Manager CLI

> Gestor de tareas por línea de comandos escrito en C++20.

## Características

- Crear tareas con título y prioridad (Baja / Media / Alta)
- Listar todas las tareas con su estado
- Marcar tareas como completadas
- Eliminar tareas por ID
- Filtrar tareas por prioridad
- Persistencia automática en archivo local

## Requisitos

- Compilador con soporte para **C++20** (GCC 11+, Clang 14+, MSVC 2019+)
- **CMake** 3.20 o superior

## Compilación

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

## Uso

```bash
./Task_Project
```

```
--- TASK MANAGER ---
1. Listar tareas
2. Anadir tarea
3. Completar tarea
4. Eliminar tarea
5. Buscar por prioridad
6. Salir
Opcion:
```

## Estructura del proyecto

```
Task_Project/
├── CMakeLists.txt
├── .gitignore
├── README.md
└── src/
    ├── main.cpp
    ├── Task.cpp
    ├── TaskManager.cpp
    ├── MenuHandler.cpp
    └── include/
        ├── Task.h
        ├── TaskManager.h
        └── MenuHandler.h
```

