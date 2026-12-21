#include "Customer.h"

#include <iostream>

Customer::Customer()
    : customerID(""), name(""), username(""), password("") {}

Customer::Customer(std::string id, std::string name, std::string username, std::string password)
    : customerID(std::move(id)),
      name(std::move(name)),
      username(std::move(username)),
      password(std::move(password)) {}

std::string Customer::getCustomerID() const { return customerID; }
std::string Customer::getName() const { return name; }
std::string Customer::getUsername() const { return username; }
std::string Customer::getPassword() const { return password; }

void Customer::setCustomerID(const std::string& id) { customerID = id; }
void Customer::setName(const std::string& n) { name = n; }
void Customer::setUsername(const std::string& u) { username = u; }
void Customer::setPassword(const std::string& p) { password = p; }

bool Customer::checkCredentials(const std::string& user, const std::string& pass) const {
    if (username.empty() || password.empty() || user.empty() || pass.empty()) {
        return false;
    }
    return username == user && password == pass;
}

void Customer::display() const {
    std::cout << "ID: " << customerID
              << " | Name: " << name
              << " | Username: " << username << '\n';
}
