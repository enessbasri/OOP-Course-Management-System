
#include "Exam.h"
#include <stdexcept>

Exam::Exam(string n, double w, double minS)
    : Assessment(n, w) {

    if (minS < 0 || minS > 100) {
        throw invalid_argument("Invalid minimum score.");
    }

    minScore = minS;
}

double Exam::getMaxScore() const {
    return 100;
}

double Exam::contribution(double score) const {
    if (!validateScore(score)) {
        throw invalid_argument("Invalid exam score.");
    }

    return weight * score / 100.0;
}

bool Exam::isPassing(double score) const {
    return score >= minScore;
}
