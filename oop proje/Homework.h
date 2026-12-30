
#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

class Homework : public Assessment {
private:
    double maxScore;

public:
    Homework(string n, double w, double maxS);

    double getMaxScore() const override;

    double contribution(double score) const override;
};

#endif
