
#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User {
private:
    int maxCredits;

public:
    Student(int id, string n, string u, string p, int maxC);

    string getRole() const override;

    void showMenu(Department& dept) override;

    void printProperties() const override;

    int getMaxCredits() const;
};

#endif
#pragma once
