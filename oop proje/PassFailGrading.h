#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H

#include "GradingPolicy.h"

class PassFailGrading : public GradingPolicy {
public:
    string letterFor(double average, bool passed) const override;
};

#endif