#include <iostream>
#include <string>
#include <stdexcept>

#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"

using namespace std;

int main() {

    Department dept("Computer Engineering");

    try {

        // Create instructors
        Instructor* i1 = new Instructor(
            101, "Yunus Kirca", "yunus", "1234", "Dr.");

        Instructor* i2 = new Instructor(
            102, "Ahmet Telceken", "ahmet", "1234", "Prof.");

        dept.addUser(i1);
        dept.addUser(i2);

        // Create students
        Student* s1 = new Student(
            1001, "Metin", "metin", "1234", 20);

        Student* s2 = new Student(
            1002, "Musab", "musab", "1234", 20);

        Student* s3 = new Student(
            1003, "Eness", "eness", "1234", 25);

        Student* s4 = new Student(
            1004, "Zeynep", "zeynep", "1234", 25);

        Student* s5 = new Student(
            1005, "Hatice", "hatice", "1234", 30);

        dept.addUser(s1);
        dept.addUser(s2);
        dept.addUser(s3);
        dept.addUser(s4);
        dept.addUser(s5);

        // Create courses
        Course* c1 = new Course(
            201, "Object Oriented Programming",
            6, 3, i1, new LetterGrading());

        Course* c2 = new Course(
            202, "Data Structures",
            5, 5, i1, new LetterGrading());

        Course* c3 = new Course(
            203, "Database Management Systems",
            5, 5, i2, new LetterGrading());

        Course* c4 = new Course(
            204, "Computer Engineering Lab",
            6, 5, i2, new PassFailGrading());

        dept.addCourse(c1);
        dept.addCourse(c2);
        dept.addCourse(c3);
        dept.addCourse(c4);

        // Object Oriented Programming assessments
        c1->addAssessment(new Exam("Midterm", 30, 0));
        c1->addAssessment(new Homework("Homework", 20, 50));
        c1->addAssessment(new Exam("Final", 50, 40));

        // Data Structures assessments
        c2->addAssessment(new Exam("Midterm", 30, 0));
        c2->addAssessment(new Project("Project", 30, 10));
        c2->addAssessment(new Exam("Final", 40, 40));

        // Database Management Systems assessments
        c3->addAssessment(new Homework("Homework", 20, 100));
        c3->addAssessment(new Project("Project", 30, 10));
        c3->addAssessment(new Exam("Final", 50, 40));

        // Computer Engineering Lab assessments
        c4->addAssessment(new Homework("Lab Work", 30, 50));
        c4->addAssessment(new Project("Project", 40, 10));
        c4->addAssessment(new Exam("Lab Exam", 30, 50));

        // Initial student enrollments
        dept.enroll(s1, 201);
        dept.enroll(s1, 202);

        dept.enroll(s2, 201);
        dept.enroll(s2, 203);

        dept.enroll(s3, 202);
        dept.enroll(s3, 204);

        dept.enroll(s4, 203);
        dept.enroll(s4, 204);

        dept.enroll(s5, 202);
        dept.enroll(s5, 203);

        // Login system
        string username;
        string password;

        while (true) {

            cout << "\n============================\n";
            cout << " COURSE MANAGEMENT SYSTEM\n";
            cout << "============================\n";

            cout << dept.getName() << endl;

            cout << "\nEnter username (0 to exit): ";

            if (!(cin >> username)) {
                break;
            }

            if (username == "0") {
                break;
            }

            cout << "Enter password: ";

            if (!(cin >> password)) {
                break;
            }

            User* u = dept.login(username, password);

            if (u == nullptr) {
                cout << "Invalid username or password." << endl;
            }

            else {
                cout << "\nLogin successful!" << endl;

                u->showMenu(dept);
            }
        }
    }

    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    cout << "\nProgram ended." << endl;

    return 0;
}