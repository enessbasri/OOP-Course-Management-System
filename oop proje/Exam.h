
#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : public Assessment {
private:
    double minScore;

public:
    Exam(string n, double w, double minS);

    double getMaxScore() const override;

    double contribution(double score) const override;

    bool isPassing(double score) const override;
};

#endif
