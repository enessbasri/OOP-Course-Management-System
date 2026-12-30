#include "LetterGrading.h"
#include <cmath>

string LetterGrading::letterFor(double average, bool passed) const {

    if (!passed) {
        return "FF";
    }

    // Round the average to two decimal places
    average = round(average * 100.0) / 100.0;

    if (average >= 90)
        return "AA";
    else if (average >= 85)
        return "BA";
    else if (average >= 80)
        return "BB";
    else if (average >= 75)
        return "CB";
    else if (average >= 70)
        return "CC";
    else if (average >= 65)
        return "DC";
    else if (average >= 60)
        return "DD";
    else if (average >= 50)
        return "FD";
    else
        return "FF";
}