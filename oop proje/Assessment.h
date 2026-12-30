
#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>
using namespace std;

class Assessment {
protected:
    string name;
    double weight;

public:
    Assessment(string n, double w);

    virtual ~Assessment();

    string getName() const;
    double getWeight() const;

    virtual double getMaxScore() const = 0;

    bool validateScore(double score) const;

    virtual double contribution(double score) const = 0;

    virtual bool isPassing(double score) const;
};

#endif
