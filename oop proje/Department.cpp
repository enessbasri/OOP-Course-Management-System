#include "Department.h"
#include <iostream>
#include <stdexcept>

template <typename T>
void deleteObjects(vector<T*>& objects) {

    for (int i = 0; i < objects.size(); i++) {
        delete objects[i];
    }

    objects.clear();
}

Department::Department(string n) {
    name = n;
}

Department::~Department() {
    deleteObjects(courses);
    deleteObjects(users);
}

string Department::getName() const {
    return name;
}

void Department::addUser(User* u) {

    if (u == nullptr) {
        throw std::invalid_argument("Invalid user.");
    }

    for (int i = 0; i < users.size(); i++) {

        if (users[i]->getID() == u->getID()) {
            throw std::runtime_error("User ID already exists.");
        }
    }

    users.push_back(u);
}

void Department::addCourse(Course* c) {

    if (c == nullptr) {
        throw std::invalid_argument("Invalid course.");
    }

    for (int i = 0; i < courses.size(); i++) {

        if (courses[i]->getCourseID() == c->getCourseID()) {
            throw std::runtime_error("Course ID already exists.");
        }
    }

    courses.push_back(c);
}

User* Department::login(string user, string pass) const {

    for (int i = 0; i < users.size(); i++) {

        if (users[i]->checkAccount(user, pass)) {
            return users[i];
        }
    }

    return nullptr;
}

Course* Department::findCourse(int courseID) const {

    for (int i = 0; i < courses.size(); i++) {

        if (courses[i]->getCourseID() == courseID) {
            return courses[i];
        }
    }

    throw std::runtime_error("Course not found.");
}

int Department::totalCredits(int studentID) const {

    int total = 0;

    for (int i = 0; i < courses.size(); i++) {

        if (courses[i]->isEnrolled(studentID)) {
            total += courses[i]->getCredits();
        }
    }

    return total;
}

void Department::enroll(Student* s, int courseID) {

    if (s == nullptr) {
        throw std::invalid_argument("Invalid student.");
    }

    Course* c = findCourse(courseID);

    int currentCredits = totalCredits(s->getID());

    if (currentCredits + c->getCredits() > s->getMaxCredits()) {
        throw std::runtime_error("Maximum credit limit exceeded.");
    }

    c->enroll(s);
}

void Department::drop(Student* s, int courseID) {

    if (s == nullptr) {
        throw std::invalid_argument("Invalid student.");
    }

    Course* c = findCourse(courseID);

    c->drop(s->getID());
}

void Department::listCourses() const {

    cout << "\n===== ALL COURSES =====\n";

    for (int i = 0; i < courses.size(); i++) {

        courses[i]->printProperties();

        cout << "------------------------\n";
    }
}

void Department::listStudentCourses(int studentID) const {

    bool found = false;

    cout << "\n===== MY COURSES =====\n";

    for (int i = 0; i < courses.size(); i++) {

        if (courses[i]->isEnrolled(studentID)) {

            courses[i]->printStudentGrade(studentID);

            found = true;
        }
    }

    if (!found) {
        cout << "No enrolled courses." << endl;
    }

    cout << "\nTotal Credits: "
        << totalCredits(studentID) << endl;
}

void Department::listInstructorCourses(int instructorID) const {

    bool found = false;

    cout << "\n===== MY COURSES =====\n";

    for (int i = 0; i < courses.size(); i++) {

        if (courses[i]->getInstructor()->getID() == instructorID) {

            courses[i]->printProperties();

            found = true;
        }
    }

    if (!found) {
        cout << "No assigned courses." << endl;
    }
}

