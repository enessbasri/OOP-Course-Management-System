#include "Enrollment.h"
#include <stdexcept>
#include <cmath>

Enrollment::Enrollment(Student* s, int assessmentCount) {

    student = s;
    average = 0;
    letterGrade = "-";

    // Initialize all scores to zero
    for (int i = 0; i < assessmentCount; i++) {
        scores.push_back(0);
    }
}

Student* Enrollment::getStudent() const {
    return student;
}

double Enrollment::getAverage() const {
    return average;
}

string Enrollment::getLetterGrade() const {
    return letterGrade;
}

double Enrollment::getScore(int index) const {

    if (index < 0 || index >= scores.size()) {
        throw std::out_of_range("Invalid assessment index.");
    }

    return scores[index];
}

void Enrollment::addScore() {
    scores.push_back(0);
}

void Enrollment::setScore(int index, double score) {

    if (index < 0 || index >= scores.size()) {
        throw std::out_of_range("Invalid assessment index.");
    }

    if (score < 0) {
        throw std::invalid_argument("Invalid score.");
    }

    scores[index] = score;
}

void Enrollment::calculateAverage(
    const vector<Assessment*>& assessments) {

    average = 0;

    for (int i = 0; i < assessments.size(); i++) {
        average += assessments[i]->contribution(scores[i]);
    }

    // The final average cannot exceed 100
    if (average > 100) {
        average = 100;
    }

    average = round(average * 100.0) / 100.0;
}

bool Enrollment::checkPassing(
    const vector<Assessment*>& assessments) const {

    for (int i = 0; i < assessments.size(); i++) {

        if (!assessments[i]->isPassing(scores[i])) {
            return false;
        }
    }

    return true;
}

void Enrollment::calculateGrade(
    const vector<Assessment*>& assessments,
    GradingPolicy* policy) {

    calculateAverage(assessments);

    bool passed = checkPassing(assessments);

    letterGrade = policy->letterFor(average, passed);
}