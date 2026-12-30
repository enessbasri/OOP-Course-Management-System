#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include "Student.h"
#include "Assessment.h"
#include "GradingPolicy.h"
#include <vector>

using namespace std;

class Enrollment {
private:
    Student* student;
    vector<double> scores;
    double average;
    string letterGrade;

public:
    Enrollment(Student* s, int assessmentCount);

    Student* getStudent() const;
    double getAverage() const;
    string getLetterGrade() const;
    double getScore(int index) const;

    void addScore();
    void setScore(int index, double score);

    void calculateAverage(
        const vector<Assessment*>& assessments);

    bool checkPassing(
        const vector<Assessment*>& assessments) const;

    void calculateGrade(
        const vector<Assessment*>& assessments,
        GradingPolicy* policy);
};

#endif