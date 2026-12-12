#include "Admin.h"

Admin::Admin(const std::string& adminID, const std::string& username, const std::string& password)
    : adminID(adminID), username(username), password(password) {}

const std::string& Admin::getAdminID() const { return adminID; }
void Admin::setAdminID(const std::string& value) { adminID = value; }
const std::string& Admin::getUsername() const { return username; }
void Admin::setUsername(const std::string& value) { username = value; }
const std::string& Admin::getPassword() const { return password; }
void Admin::setPassword(const std::string& value) { password = value; }

bool Admin::validateCredentials(const std::string&, const std::string&) const {
    // TODO(member 4): compare credentials. Reject invalid or empty inputs.
    return false;
}
