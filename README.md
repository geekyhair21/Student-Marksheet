# Student Marksheet CLI

A command-line Student Marksheet Management System built using C++.

## Features

- **Add Students:** Add student records containing their name, division, roll number, and marks.
- **Edit Details:** Modify an existing student's name, division, roll number, or marks.
- **Sort by Marks:** Sort student records in descending order of marks.
- **Sort by Roll Number:** Sort student records in ascending order of roll number.
- **Display Marksheet:** View student records for a selected division.
- **File Persistence:** Automatically loads previously saved records when the program starts and saves changes to `students.txt`.

## Concepts Used

This project helped me understand and apply the following C++ concepts:

- Structures (`struct`)
- Functions and function declarations
- Pass by reference and const reference
- `std::vector` and `std::string`
- Iteration and conditional statements
- STL algorithms
- Comparators
- File handling (`std::ifstream`, `std::ofstream`)
- Reading input using `std::cin` and `std::getline`

## Requirements

- A C++ compiler
- C++11 or later

## Compilation and Execution

Clone the repository:

```bash
git clone <repository-url>
cd Student-Marksheet
```

Compile the program:

```bash
g++ -std=c++11 studentmarksheet.cpp -o studentmarksheet
```

Run it:

```bash
./studentmarksheet
```

## Data Storage

Student records are stored locally in a file named `students.txt`.

Each record follows this format:

```text
Division|Name|RollNumber|Marks
A|Alex Smith|101|92.5
B|John Doe|102|85
```

The program loads saved records when it starts and updates the file when student details are added or edited.

## Limitations

- The program expects valid numeric input.
- Student names should not contain the `|` delimiter.
- The application uses a local text file rather than a database.

## About

This is my first C++ project, developed as part of my journey toward becoming a better programmer.
