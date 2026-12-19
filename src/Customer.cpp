#include "Customer.h"
#include <iostream>

Customer::Customer() {
    customerID = "";
    name = "";
    username = "";
    password = "";
}

Customer::Customer(string id, string name, string username, string password) {
    this->customerID = id;
    this->name = name;
    this->username = username;
    this->password = password;
}

string Customer::getCustomerID() const { return customerID; }
string Customer::getName() const { return name; }
string Customer::getUsername() const { return username; }

void Customer::setCustomerID(const string& id) { customerID = id; }
void Customer::setName(const string& n) { name = n; }
void Customer::setUsername(const string& u) { username = u; }
void Customer::setPassword(const string& p) { password = p; }

bool Customer::checkCredentials(const string& user, const string& pass) const {
    return username == user && password == pass;
}

void Customer::display() const {
    cout << "ID: " << customerID << " | Name: " << name
         << " | Username: " << username << endl;
}
