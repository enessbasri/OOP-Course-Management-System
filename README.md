# Course Management System

## Project Description

This project was developed for the Object-Oriented Programming I course at Eskişehir Osmangazi University, Department of Computer Engineering, during the 2026–2027 Fall Semester.

The project is a console-based Course Management System developed in C++. It allows students and instructors to perform course registration, assessment management and grading operations.

## Features

### Student
- View available courses.
- Enroll in and drop courses.
- View enrolled courses and grades.
- Check course capacity and maximum credit limits.

### Instructor
- View assigned courses.
- Add assessments (Exam, Homework and Project).
- Change grading policies.
- Start the grading process.
- Enter student scores.
- Finalize grades.
- View student grade lists.

## Object-Oriented Programming Concepts

The project demonstrates the following C++ concepts:

- Encapsulation
- Abstraction
- Inheritance
- Polymorphism
- Virtual functions
- Templates
- Exception handling
- STL vectors
- Dynamic memory management

## Class Structure

The system consists of 13 classes:

| Class | Description |
|---|---|
| User | Abstract base class for users |
| Student | Student information and operations |
| Instructor | Instructor information and operations |
| Assessment | Abstract base class for assessments |
| Exam | Exam assessment |
| Homework | Homework assessment |
| Project | Project assessment |
| GradingPolicy | Abstract base class for grading policies |
| LetterGrading | Letter-based grading system |
| PassFailGrading | Pass/Fail grading system |
| Enrollment | Student enrollment and grade information |
| Course | Course and assessment management |
| Department | User, course and enrollment management |

## How to Run

1. Clone or download this repository.
2. Open the solution file in Microsoft Visual Studio.
3. Build the solution using `Ctrl + Shift + B`.
4. Run the program using `Ctrl + F5`.
5. Log in using one of the test accounts below.

## Test Accounts

| Role | Username | Password |
|---|---|---|
| Instructor | ahmet | 1234 |
| Instructor | yunus | 1234 |
| Student | metin | 1234 |
| Student | musab | 1234 |
| Student | eness | 1234 |
| Student | zeynep | 1234 |
| Student | hatice | 1234 |

All accounts are fictional and provided for testing purposes.

## Technologies Used

- Programming Language: C++
- IDE: Microsoft Visual Studio
- Version Control: Git and GitHub

## Limitations

The system stores data in memory. All changes to enrollments, scores and course statuses are reset when the program is restarted.

## Author

**Anass Basri**

Eskişehir Osmangazi University  
Department of Computer Engineering  
Object-Oriented Programming I  
2026–2027 Fall Semester

## Purpose

This project was developed for educational purposes to demonstrate the practical application of object-oriented programming concepts in C++.
