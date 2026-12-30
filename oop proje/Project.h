
#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

class Project : public Assessment {
private:
    double bonusLimit;

public:
    Project(string n, double w, double bonus);

    double getMaxScore() const override;

    double contribution(double score) const override;
};

#endif
