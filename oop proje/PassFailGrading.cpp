#include "PassFailGrading.h"

string PassFailGrading::letterFor(double average, bool passed) const {

    if (average >= 60 && passed) {
        return "YT";
    }
    else {
        return "YZ";
    }
}