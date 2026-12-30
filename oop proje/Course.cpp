#include "Course.h"
#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <cmath>

Course::Course(int id, string n, int cr, int cap,
    Instructor* inst, GradingPolicy* p) {

    if (cr <= 0 || cap <= 0) {
        throw std::invalid_argument("Invalid credits or capacity.");
    }

    if (inst == nullptr || p == nullptr) {
        throw std::invalid_argument("Invalid instructor or policy.");
    }

    courseID = id;
    name = n;
    credits = cr;
    capacity = cap;
    instructor = inst;
    policy = p;
    status = Open;
}

Course::~Course() {

    for (int i = 0; i < assessments.size(); i++) {
        delete assessments[i];
    }

    delete policy;
}

int Course::getCourseID() const {
    return courseID;
}

string Course::getName() const {
    return name;
}

int Course::getCredits() const {
    return credits;
}

int Course::getCapacity() const {
    return capacity;
}

int Course::getEnrollmentCount() const {
    return enrollments.size();
}

Instructor* Course::getInstructor() const {
    return instructor;
}

CourseStatus Course::getStatus() const {
    return status;
}

bool Course::isEnrolled(int studentID) const {

    for (int i = 0; i < enrollments.size(); i++) {

        if (enrollments[i].getStudent()->getID() == studentID) {
            return true;
        }
    }

    return false;
}

double Course::getTotalWeight() const {

    double total = 0;

    for (int i = 0; i < assessments.size(); i++) {
        total += assessments[i]->getWeight();
    }

    return total;
}

void Course::addAssessment(Assessment* a) {

    if (a == nullptr) {
        throw std::invalid_argument("Invalid assessment.");
    }

    if (status != Open) {
        delete a;
        throw std::runtime_error("Course is not open.");
    }

    if (getTotalWeight() + a->getWeight() > 100.000001) {
        delete a;
        throw std::runtime_error("Total weight cannot exceed 100.");
    }

    assessments.push_back(a);

    // Add a new score for every enrolled student
    for (int i = 0; i < enrollments.size(); i++) {
        enrollments[i].addScore();
    }
}

void Course::setPolicy(GradingPolicy* p) {

    if (p == nullptr) {
        throw std::invalid_argument("Invalid grading policy.");
    }

    if (p == policy) {
        return;
    }

    if (status != Open) {
        delete p;
        throw std::runtime_error("Course is not open.");
    }

    delete policy;
    policy = p;
}

void Course::enroll(Student* s) {

    if (status != Open) {
        throw std::runtime_error("Course is not open.");
    }

    if (s == nullptr) {
        throw std::invalid_argument("Invalid student.");
    }

    if (isEnrolled(s->getID())) {
        throw std::runtime_error("Student is already enrolled.");
    }

    if (enrollments.size() >= capacity) {
        throw std::runtime_error("Course is full.");
    }

    Enrollment e(s, assessments.size());

    enrollments.push_back(e);
}

void Course::drop(int studentID) {

    if (status != Open) {
        throw std::runtime_error("Course is not open.");
    }

    for (int i = 0; i < enrollments.size(); i++) {

        if (enrollments[i].getStudent()->getID() == studentID) {

            enrollments.erase(enrollments.begin() + i);

            return;
        }
    }

    throw std::runtime_error("Student is not enrolled.");
}

void Course::startGrading() {

    if (status != Open) {
        throw std::runtime_error("Course is not open.");
    }

    if (fabs(getTotalWeight() - 100.0) > 0.000001) {
        throw std::runtime_error("Total weight must be 100.");
    }

    if (assessments.size() < 3) {
        throw std::runtime_error("At least 3 assessments are required.");
    }

    status = Grading;
}

void Course::enterScore(int studentID, int index, double score) {

    if (status != Grading) {
        throw std::runtime_error("Course is not in grading phase.");
    }

    if (index < 0 || index >= assessments.size()) {
        throw std::out_of_range("Invalid assessment index.");
    }

    if (!assessments[index]->validateScore(score)) {
        throw std::invalid_argument("Invalid score.");
    }

    for (int i = 0; i < enrollments.size(); i++) {

        if (enrollments[i].getStudent()->getID() == studentID) {

            enrollments[i].setScore(index, score);

            return;
        }
    }

    throw std::runtime_error("Student is not enrolled.");
}

void Course::finalizeGrades() {

    if (status != Grading) {
        throw std::runtime_error("Course is not in grading phase.");
    }

    for (int i = 0; i < enrollments.size(); i++) {

        enrollments[i].calculateGrade(assessments, policy);
    }

    status = Finalized;
}

void Course::printProperties() const {

    cout << "\nCourse ID: " << courseID << endl;
    cout << "Course Name: " << name << endl;
    cout << "Credits: " << credits << endl;
    cout << "Instructor: " << instructor->getName() << endl;

    cout << "Capacity: " << enrollments.size()
        << "/" << capacity << endl;

    cout << "Status: ";

    if (status == Open)
        cout << "Open";
    else if (status == Grading)
        cout << "Grading";
    else
        cout << "Finalized";

    cout << endl;
}

void Course::printAssessments() const {

    cout << "\n--- Assessments ---\n";

    for (int i = 0; i < assessments.size(); i++) {

        cout << i + 1 << ". "
            << assessments[i]->getName()
            << " | Weight: "
            << assessments[i]->getWeight() << "%"
            << " | Max Score: "
            << assessments[i]->getMaxScore()
            << endl;
    }

    cout << "Total Weight: " << getTotalWeight() << "%" << endl;
}

void Course::printGradeList() const {

    cout << "\n--- Grade List: " << name << " ---\n";

    for (int i = 0; i < enrollments.size(); i++) {

        cout << "\nStudent ID: "
            << enrollments[i].getStudent()->getID() << endl;

        cout << "Name: "
            << enrollments[i].getStudent()->getName() << endl;

        for (int j = 0; j < assessments.size(); j++) {

            cout << assessments[j]->getName() << ": "
                << enrollments[i].getScore(j) << endl;
        }

        if (status == Finalized) {

            cout << fixed << setprecision(2);

            cout << "Average: "
                << enrollments[i].getAverage() << endl;

            cout << "Letter Grade: "
                << enrollments[i].getLetterGrade() << endl;
        }
    }
}

void Course::printStudentGrade(int studentID) const {

    for (int i = 0; i < enrollments.size(); i++) {

        if (enrollments[i].getStudent()->getID() == studentID) {

            cout << "\nCourse: " << name << endl;

            for (int j = 0; j < assessments.size(); j++) {

                cout << assessments[j]->getName() << ": "
                    << enrollments[i].getScore(j) << endl;
            }

            if (status == Finalized) {

                cout << fixed << setprecision(2);

                cout << "Average: "
                    << enrollments[i].getAverage() << endl;

                cout << "Letter Grade: "
                    << enrollments[i].getLetterGrade() << endl;
            }
            else {
                cout << "Grades are not finalized yet." << endl;
            }

            return;
        }
    }

    throw std::runtime_error("Student is not enrolled.");
}

