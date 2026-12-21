# Intelligent Disaster Relief Coordination & Resource Allocation Engine

## 1. Project Overview

The **Intelligent Disaster Relief Coordination & Resource Allocation Engine** is a C++-based project designed to support disaster incident management and demonstrate the practical application of Data Structures and Algorithms.

The system focuses on organizing disaster incidents, managing records, maintaining operation history, and exploring efficient data management techniques.

## 2. Problem Statement

During natural disasters and emergencies, managing incident information efficiently is important for effective coordination.

This project explores how different data structures can help organize, search, update, delete, and manage disaster-related records.

## 3. Objectives

- Develop a console-based disaster incident management system.
- Implement custom data structures using C++.
- Support incident insertion, searching, updating, and deletion.
- Maintain operation history and support undo functionality.
- Analyze the time and memory performance of different data structures.

## 4. Data Structures

The project codebase includes implementations of:

| Data Structure           | Purpose                                        |
| ------------------------ | ---------------------------------------------- |
| Dynamic Array            | Store and manage incident records              |
| Stack                    | Maintain operation history and undo operations |
| Linked List              | Manage dynamically stored incident records     |
| Queue                    | Manage incidents using FIFO order              |
| Binary Search Tree (BST) | Organize incidents using their IDs             |

## 5. Project Structure

```text
Intelligent Disaster Relief/
│
├── src/
│   ├── experiments/
│   │   ├── code_1.cpp
│   │   ├── code_2.cpp
│   │   ├── code_3.cpp
│   │   ├── code_4.cpp
│   │   ├── code_5.cpp
│   │   └── code_6.cpp
│   │
│   └── main.cpp
│
├── data_scripts/
├── benchmarks/
├── report/
├── .gitignore
└── README.md
```

## 6. Technologies Used

- Programming Language: C++
- Compiler Standard: C++17
- Version Control: Git
- Repository Hosting: GitHub

## 7. Compilation and Execution

### Windows (MSYS2 UCRT64)

Compile the project from the root directory:

```powershell
C:\msys64\ucrt64\bin\g++.exe -std=c++17 src/main.cpp -o main.exe
```

Run:

```powershell
.\main.exe
```

### Requirements

- C++ compiler supporting C++17
- Windows or another compatible development environment

## 8. Current Features

- Add incident records
- Display all incidents
- Search incidents by ID
- Update incident information
- Delete incidents
- Validate user input
- Maintain operation history
- Undo the last supported operation
- Display array information

## 9. Performance Analysis

Performance benchmarking and memory analysis are part of the project objectives.

The project will evaluate the implemented data structures using different dataset sizes and compare their practical execution performance.

## 10. Project Status

**Development in Progress**

More features, benchmarking results, testing, and documentation will be added as development continues.

## 11. Repository

GitHub: [Intelligent Disaster Relief Coordination & Resource Allocation Engine](https://github.com/saadkhan32114-dotcom/DS-Project-250901014-AI-02)
