
#include "User.h"

User::User(int id, string n, string u, string p) {
    userID = id;
    name = n;
    username = u;
    password = p;
}

User::~User() {}

int User::getID() const {
    return userID;
}

string User::getName() const {
    return name;
}

bool User::checkAccount(string user, string pass) const {
    return username == user && password == pass;
}
