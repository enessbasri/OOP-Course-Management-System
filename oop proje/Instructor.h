
#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"

class Instructor : public User {
private:
    string title;

public:
    Instructor(int id, string n, string u, string p, string t);

    string getRole() const override;

    void showMenu(Department& dept) override;

    void printProperties() const override;

    string getTitle() const;
};

#endif
