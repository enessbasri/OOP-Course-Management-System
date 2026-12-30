#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>
#include "Instructor.h"
#include "Enrollment.h"
#include "Assessment.h"
#include "GradingPolicy.h"

using namespace std;

enum CourseStatus {
    Open,
    Grading,
    Finalized
};

class Course {
private:
    int courseID;
    string name;
    int credits;
    int capacity;

    Instructor* instructor;
    vector<Assessment*> assessments;
    vector<Enrollment> enrollments;
    GradingPolicy* policy;

    CourseStatus status;

public:
    Course(int id, string n, int cr, int cap,
        Instructor* inst, GradingPolicy* p);

    ~Course();

    int getCourseID() const;
    string getName() const;
    int getCredits() const;
    int getCapacity() const;
    int getEnrollmentCount() const;

    Instructor* getInstructor() const;
    CourseStatus getStatus() const;

    bool isEnrolled(int studentID) const;
    double getTotalWeight() const;

    void addAssessment(Assessment* a);
    void setPolicy(GradingPolicy* p);

    void enroll(Student* s);
    void drop(int studentID);

    void startGrading();
    void enterScore(int studentID, int index, double score);
    void finalizeGrades();

    void printProperties() const;
    void printAssessments() const;
    void printGradeList() const;
    void printStudentGrade(int studentID) const;

    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;
};

#endif