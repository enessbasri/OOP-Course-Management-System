#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>
#include "User.h"
#include "Student.h"
#include "Course.h"

using namespace std;

class Department {
private:
    string name;
    vector<User*> users;
    vector<Course*> courses;

public:
    Department(string n);
    ~Department();

    string getName() const;

    void addUser(User* u);
    void addCourse(Course* c);

    User* login(string user, string pass) const;
    Course* findCourse(int courseID) const;

    int totalCredits(int studentID) const;

    void enroll(Student* s, int courseID);
    void drop(Student* s, int courseID);

    void listCourses() const;
    void listStudentCourses(int studentID) const;
    void listInstructorCourses(int instructorID) const;

    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;
};

#endif