Student Record Management System

A menu-driven, file-based student record management application developed using C.

Overview :

The Student Record Management System is a console-based application designed to manage student information through a simple menu-driven interface.

It allows users to create, add, display, search, update and delete student records. The application uses file handling to store records in a local text file, making the information available across program sessions.

Features :

- Create Student Records – Create multiple student records at once.
- Add Student – Add new records while retaining existing data.
- Display Students – View all stored student records in a tabular format.
- Search Student – Find a student using their unique Student ID.
- Update Student – Modify a student's name and marks.
- Delete Student – Delete a selected record with confirmation.
- Duplicate ID Prevention – Prevent duplicate Student IDs.
- Input Validation – Validate student IDs, names and marks.
- Persistent Storage – Save and retrieve records using file handling.
- File Data Validation – Check stored records for invalid or inconsistent data.

Technologies & Concepts :

Category| Details
Programming Language| C
Data Organization| Structures and Arrays
Program Design| User-defined Functions
Storage| Text File
File Operations| "fopen()", "fscanf()", "fprintf()", "fclose()"
String Handling| Standard C string functions
Application Operations| CRUD (Create, Read, Update, Delete)

Student Record Fields :

Each student record contains the following information:

Field| Description
Student ID| Unique positive integer
Name| Student's name
Marks| Student's marks (0–100)

Getting Started

Prerequisites

- GCC compiler or any compatible C compiler.
- A terminal, command prompt or C development environment.

Compilation

Compile the source code using GCC:

gcc student_record_management.c -o student_record_management

Execution

Windows:

student_record_management.exe

Linux / macOS:

./student_record_management

Data Storage

Student records are stored in a local text file named "students.txt".

The file is created automatically when records are saved for the first time. Previously saved records are loaded when the application starts.

The records use a pipe-separated format:

Total Students: 2

101|Rahul|85.50
102|Priya|92.00

The example above illustrates the storage format.

Project Structure

student-record-management-system-c/
│
├── student_record_management.c
├── README.md
└── .gitignore

Current Limitations

- Supports a maximum of 100 student records.
- Student names cannot contain the pipe ("|") character.
- Uses local text-file storage instead of a database management system.
- Does not support multiple users accessing records simultaneously.
- Does not include authentication or automatic backup and recovery.
- Saving directly truncates the existing file. A write failure after truncation may result in loss of the previously saved data.

Future Improvements

Potential improvements include:

- Safer file-saving and recovery mechanisms.
- Automated testing.
- Support for larger datasets.
- Additional student information fields.


Acknowledgements :

AI tools were used for coding guidance, debugging assistance and understanding programming concepts during development.

This project is part of my learning journey in C programming.