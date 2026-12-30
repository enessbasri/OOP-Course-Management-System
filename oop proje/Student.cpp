#include "Student.h"
#include "Department.h"
#include <iostream>
#include <stdexcept>
#include <limits>

using namespace std;

Student::Student(int id, string n, string u, string p, int maxC)
    : User(id, n, u, p) {

    maxCredits = maxC;
}

string Student::getRole() const {
    return "Student";
}

int Student::getMaxCredits() const {
    return maxCredits;
}

void Student::printProperties() const {
    cout << "\n--- Student Information ---\n";
    cout << "ID: " << userID << endl;
    cout << "Name: " << name << endl;
    cout << "Role: " << getRole() << endl;
    cout << "Maximum Credits: " << maxCredits << endl;
}

void Student::showMenu(Department& dept) {

    int choice;
    int courseID;

    do {
        cout << "\n===== STUDENT MENU =====\n";
        cout << "Welcome, " << name << endl;

        cout << "1. List courses\n";
        cout << "2. Enroll in a course\n";
        cout << "3. Drop a course\n";
        cout << "4. Show my courses and grades\n";
        cout << "5. Logout\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input." << endl;
            choice = 0;
            continue;
        }

        try {

            switch (choice) {

            case 1:
                dept.listCourses();
                break;

            case 2:
                dept.listCourses();

                cout << "Enter course ID: ";
                if (!(cin >> courseID)) {
                    throw invalid_argument("Invalid course ID.");
                }

                dept.enroll(this, courseID);

                cout << "Successfully enrolled!" << endl;
                break;

            case 3:
                dept.listStudentCourses(userID);

                cout << "Enter course ID: ";
                if (!(cin >> courseID)) {
                    throw invalid_argument("Invalid course ID.");
                }

                dept.drop(this, courseID);

                cout << "Course dropped successfully!" << endl;
                break;

            case 4:
                dept.listStudentCourses(userID);
                break;

            case 5:
                cout << "Logging out..." << endl;
                break;

            default:
                cout << "Invalid choice." << endl;
            }
        }

        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }

    } while (choice != 5);
}
