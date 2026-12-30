
#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H

#include <string>
using namespace std;

class GradingPolicy {
public:
    virtual ~GradingPolicy();

    virtual string letterFor(double average, bool passed) const = 0;
};

#endif
