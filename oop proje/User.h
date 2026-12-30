
#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class Department;

class User {
protected:
    int userID;
    string name;
    string username;
    string password;

public:
    User(int id, string n, string u, string p);

    virtual ~User();

    int getID() const;
    string getName() const;

    bool checkAccount(string user, string pass) const;

    virtual string getRole() const = 0;

    virtual void showMenu(Department& dept) = 0;

    virtual void printProperties() const = 0;
};

#endif
#pragma once
