#include "Admin.h"

#include <iostream>

Admin::Admin()
    : adminID(""), username(""), password("") {}

Admin::Admin(std::string id, std::string username, std::string password)
    : adminID(std::move(id)),
      username(std::move(username)),
      password(std::move(password)) {}

std::string Admin::getAdminID() const { return adminID; }
std::string Admin::getUsername() const { return username; }
std::string Admin::getPassword() const { return password; }

void Admin::setAdminID(const std::string& id) { adminID = id; }
void Admin::setUsername(const std::string& u) { username = u; }
void Admin::setPassword(const std::string& p) { password = p; }

bool Admin::checkCredentials(const std::string& user, const std::string& pass) const {
    if (username.empty() || password.empty() || user.empty() || pass.empty()) {
        return false;
    }
    return username == user && password == pass;
}

void Admin::display() const {
    std::cout << "ID: " << adminID << " | Username: " << username << '\n';
}
