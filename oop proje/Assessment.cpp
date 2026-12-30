
#include "Assessment.h"
#include <stdexcept>

Assessment::Assessment(string n, double w) {
    if (w <= 0 || w > 100) {
        throw invalid_argument("Invalid assessment weight.");
    }

    name = n;
    weight = w;
}

Assessment::~Assessment() {}

string Assessment::getName() const {
    return name;
}

double Assessment::getWeight() const {
    return weight;
}

bool Assessment::validateScore(double score) const {
    return score >= 0 && score <= getMaxScore();
}

bool Assessment::isPassing(double score) const {
    return true;
}
