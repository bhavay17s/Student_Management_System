# Student Management System

A console-based Student Management System built in C++ using Object-Oriented Programming principles. This project demonstrates core concepts of OOP, file handling, and structured software design through a practical academic record management application.

---

## Table of Contents

- [About the Project](#about-the-project)
- [Features](#features)
- [Tech Stack](#tech-stack)
- [Project Structure](#project-structure)
- [Getting Started](#getting-started)
  - [Prerequisites](#prerequisites)
  - [Installation](#installation)
  - [Compilation](#compilation)
  - [Running the Program](#running-the-program)
- [Usage](#usage)
- [OOP Concepts Used](#oop-concepts-used)
- [File Handling](#file-handling)
- [Input Validation](#input-validation)
- [Future Improvements](#future-improvements)
- [Author](#author)

---

## About the Project

Managing student records manually is tedious and error-prone. This project provides a simple yet functional system to store, retrieve, update, and delete student academic records using file-based persistent storage — meaning all data is saved to a file and remains available even after the program is closed.

The system is entirely console-based and written in C++, making it lightweight, fast, and easy to understand. It was built as a learning project to apply Object-Oriented Programming concepts in a real-world scenario.

---

## Features

- Add new student records with name, roll number, and marks
- Search for a student by roll number
- Display all stored student records
- Update existing student information
- Delete a student record
- Persistent file-based storage — data is retained between program sessions
- Input validation to prevent incorrect or empty data entry
- Clean menu-driven interface for easy navigation

---

## Tech Stack

| Component        | Technology      |
|------------------|-----------------|
| Language         | C++             |
| Paradigm         | Object-Oriented Programming |
| Storage          | File I/O (binary/text files) |
| Interface        | Console / Terminal |
| Build Tool       | g++ / any C++ compiler |

---

## Project Structure

```
StudentManagementSystem/
│
├── main.cpp          # Entry point, menu loop and program flow
├── student.h         # Student class declaration
├── student.cpp       # Student class method definitions
├── filehandler.h     # File handling utility declarations
├── filehandler.cpp   # File read/write logic
├── students.dat      # Data file (auto-generated on first run)
└── README.md         # Project documentation
```

---

## Getting Started

### Prerequisites

You need a C++ compiler installed on your system.

- **Linux/macOS:** GCC is usually pre-installed. Check with:
  ```bash
  g++ --version
  ```
- **Windows:** Install [MinGW](https://www.mingw-w64.org/) or use an IDE like [Code::Blocks](https://www.codeblocks.org/) or [Dev-C++](https://www.bloodshed.net/).

---

### Installation

Clone the repository to your local machine:

```bash
git clone https://github.com/bhavay-sharma/student-management-system.git
cd student-management-system
```

---

### Compilation

Compile all source files using g++:

```bash
g++ main.cpp student.cpp filehandler.cpp -o student_management
```

Or compile a single-file version if applicable:

```bash
g++ main.cpp -o student_management
```

---

### Running the Program

**Linux/macOS:**
```bash
./student_management
```

**Windows:**
```bash
student_management.exe
```

---

## Usage

Once the program starts, you will see a menu like this:

```
========================================
     STUDENT MANAGEMENT SYSTEM
========================================
 1. Add Student Record
 2. Search Student by Roll Number
 3. Display All Records
 4. Update Student Record
 5. Delete Student Record
 6. Exit
========================================
Enter your choice:
```

- Enter the number corresponding to the action you want to perform.
- Follow the on-screen prompts to enter student details such as name, roll number, and marks.
- All records are automatically saved to a file (`students.dat`) so your data persists after closing the program.

---

## OOP Concepts Used

This project demonstrates the following Object-Oriented Programming concepts:

| Concept         | How It Is Applied |
|-----------------|-------------------|
| Class & Object  | `Student` class encapsulates all student-related data and behaviour |
| Encapsulation   | Private data members accessed through public getter/setter methods |
| Abstraction     | File handling logic is abstracted into a separate `FileHandler` class |
| Modularity      | Code is split across multiple files for separation of concerns |

---

## File Handling

All student records are stored persistently using C++ file streams (`fstream`). The program reads from and writes to a binary or text file depending on the implementation. This ensures:

- Data is not lost when the program is closed
- Records can be searched, updated, and deleted efficiently
- The storage approach simulates a basic database without requiring any external libraries

---

## Input Validation

The system includes input validation at every data entry point to ensure:

- Roll numbers are unique and numeric
- Names are not left blank
- Marks fall within a valid range (0–100)
- Invalid menu choices prompt the user to re-enter a valid option

This prevents corrupt or incomplete records from being saved to the file.

---

## Future Improvements

- Add sorting functionality (sort students by name or marks)
- Add a grade calculation feature
- Export records to CSV format
- Build a simple GUI using a library like Qt or SFML
- Add password protection for admin access

---

## Author

**Bhavay Sharma**
B.E. Computer Science and Engineering, Dayananda Sagar College of Engineering (2024–2028)

- GitHub: [github.com/bhavay-sharma](https://github.com/bhavay-sharma)
- LinkedIn: [linkedin.com/in/bhavay-sharma-i9](https://linkedin.com/in/bhavay-sharma-i9)
- Email: bhavay17s@gmail.com

---

*This project was developed as part of learning C++ and Object-Oriented Programming concepts.*
