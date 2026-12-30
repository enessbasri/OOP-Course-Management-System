#include "Instructor.h"
#include "Department.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <iostream>
#include <stdexcept>
#include <limits>

using namespace std;

using namespace std;

Instructor::Instructor(int id, string n, string u, string p, string t)
    : User(id, n, u, p) {

    title = t;
}

string Instructor::getRole() const {
    return "Instructor";
}

string Instructor::getTitle() const {
    return title;
}

void Instructor::printProperties() const {
    cout << "\n--- Instructor Information ---\n";
    cout << "ID: " << userID << endl;
    cout << "Name: " << name << endl;
    cout << "Role: " << getRole() << endl;
    cout << "Title: " << title << endl;
}

void Instructor::showMenu(Department& dept) {

    int choice;
    int courseID;

    do {
        cout << "\n===== INSTRUCTOR MENU =====\n";
        cout << "Welcome, " << title << " " << name << endl;

        cout << "1. Show my courses\n";
        cout << "2. Add assessment\n";
        cout << "3. Change grading policy\n";
        cout << "4. Start grading\n";
        cout << "5. Enter grades\n";
        cout << "6. Finalize grades\n";
        cout << "7. Show grade list\n";
        cout << "8. Logout\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            if (cin.eof())
                return;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input." << endl;
            choice = 0;
            continue;
        }

        try {

            if (choice == 1) {
                dept.listInstructorCourses(userID);
            }

            else if (choice >= 2 && choice <= 7) {

                dept.listInstructorCourses(userID);

                cout << "Enter course ID: ";

                if (!(cin >> courseID)) {
                    throw invalid_argument("Invalid course ID.");
                }

                Course* c = dept.findCourse(courseID);

                // Check whether the course belongs to this instructor
                if (c->getInstructor()->getID() != userID) {
                    throw runtime_error("This is not your course.");
                }

                switch (choice) {

                case 2: {
                    int type;
                    string assessmentName;
                    double weight;
                    double value;

                    cout << "\n1. Exam\n";
                    cout << "2. Homework\n";
                    cout << "3. Project\n";
                    cout << "Select assessment type: ";

                    if (!(cin >> type)) {
                        throw invalid_argument("Invalid type.");
                    }

                    if (type < 1 || type > 3) {
                        throw invalid_argument("Invalid type.");
                    }

                    cout << "Assessment name: ";
                    getline(cin >> ws, assessmentName);

                    cout << "Weight: ";
                    if (!(cin >> weight)) {
                        throw invalid_argument("Invalid weight.");
                    }

                    if (type == 1) {

                        cout << "Minimum passing score: ";
                        if (!(cin >> value)) {
                            throw invalid_argument("Invalid score.");
                        }

                        c->addAssessment(
                            new Exam(assessmentName, weight, value));
                    }

                    else if (type == 2) {

                        cout << "Maximum score: ";
                        if (!(cin >> value)) {
                            throw invalid_argument("Invalid score.");
                        }

                        c->addAssessment(
                            new Homework(assessmentName, weight, value));
                    }

                    else if (type == 3) {

                        cout << "Bonus limit: ";
                        if (!(cin >> value)) {
                            throw invalid_argument("Invalid bonus.");
                        }

                        c->addAssessment(
                            new Project(assessmentName, weight, value));
                    }

                    cout << "Assessment added successfully!" << endl;
                    break;
                }

                case 3: {
                    int policyChoice;

                    cout << "\n1. Letter Grading\n";
                    cout << "2. Pass/Fail Grading\n";
                    cout << "Select grading policy: ";

                    if (!(cin >> policyChoice)) {
                        throw invalid_argument("Invalid policy.");
                    }

                    if (policyChoice == 1) {
                        c->setPolicy(new LetterGrading());
                    }

                    else if (policyChoice == 2) {
                        c->setPolicy(new PassFailGrading());
                    }

                    else {
                        throw invalid_argument("Invalid policy.");
                    }

                    cout << "Grading policy changed!" << endl;
                    break;
                }

                case 4:
                    c->startGrading();

                    cout << "Grading started successfully!" << endl;
                    break;

                case 5: {
                    int studentID;
                    int index;
                    double score;

                    c->printGradeList();
                    c->printAssessments();

                    cout << "Enter student ID: ";
                    if (!(cin >> studentID)) {
                        throw invalid_argument("Invalid student ID.");
                    }

                    cout << "Select assessment number: ";
                    if (!(cin >> index)) {
                        throw invalid_argument("Invalid assessment.");
                    }

                    if (index <= 0) {
                        throw invalid_argument("Invalid assessment.");
                    }

                    cout << "Enter score: ";
                    if (!(cin >> score)) {
                        throw invalid_argument("Invalid score.");
                    }

                    c->enterScore(studentID, index - 1, score);

                    cout << "Score saved successfully!" << endl;
                    break;
                }

                case 6:
                    c->finalizeGrades();

                    cout << "Grades finalized successfully!" << endl;
                    break;

                case 7:
                    c->printGradeList();
                    break;
                }
            }

            else if (choice == 8) {
                cout << "Logging out..." << endl;
            }

            else {
                cout << "Invalid choice." << endl;
            }
        }

        catch (const exception& e) {

            cout << "Error: " << e.what() << endl;

            if (cin.eof())
                return;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }

    } while (choice != 8);
}
