
#include "Homework.h"
#include <stdexcept>

Homework::Homework(string n, double w, double maxS)
    : Assessment(n, w) {

    if (maxS <= 0) {
        throw invalid_argument("Invalid homework maximum score.");
    }

    maxScore = maxS;
}

double Homework::getMaxScore() const {
    return maxScore;
}

double Homework::contribution(double score) const {
    if (!validateScore(score)) {
        throw invalid_argument("Invalid homework score.");
    }

    return weight * score / maxScore;
}
