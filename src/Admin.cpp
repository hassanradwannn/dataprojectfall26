#include "Admin.h"
#include <iostream>

Admin::Admin() {
    adminID = "";
    username = "";
    password = "";
}

Admin::Admin(string id, string username, string password) {
    this->adminID = id;
    this->username = username;
    this->password = password;
}

string Admin::getAdminID() const { return adminID; }
string Admin::getUsername() const { return username; }
string Admin::getPassword() const { return password; }

void Admin::setAdminID(const string& id) { adminID = id; }
void Admin::setUsername(const string& u) { username = u; }
void Admin::setPassword(const string& p) { password = p; }

bool Admin::checkCredentials(const string& user, const string& pass) const {
    return username == user && password == pass;
}

void Admin::display() const {
    cout << "ID: " << adminID << " | Username: " << username << endl;
}
