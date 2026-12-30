
#include "Project.h"
#include <stdexcept>

Project::Project(string n, double w, double bonus)
    : Assessment(n, w) {

    if (bonus < 0) {
        throw invalid_argument("Invalid bonus limit.");
    }

    bonusLimit = bonus;
}

double Project::getMaxScore() const {
    return 100 + bonusLimit;
}

double Project::contribution(double score) const {
    if (!validateScore(score)) {
        throw invalid_argument("Invalid project score.");
    }

    return weight * score / 100.0;
}
