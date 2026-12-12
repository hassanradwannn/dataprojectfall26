#include "Customer.h"

Customer::Customer(const std::string& customerID, const std::string& name, const std::string& username, const std::string& password)
    : customerID(customerID), name(name), username(username), password(password) {}

const std::string& Customer::getCustomerID() const { return customerID; }
void Customer::setCustomerID(const std::string& value) { customerID = value; }
const std::string& Customer::getName() const { return name; }
void Customer::setName(const std::string& value) { name = value; }
const std::string& Customer::getUsername() const { return username; }
void Customer::setUsername(const std::string& value) { username = value; }
const std::string& Customer::getPassword() const { return password; }
void Customer::setPassword(const std::string& value) { password = value; }

bool Customer::validateCredentials(const std::string&, const std::string&) const {
    // TODO(member 2): compare credentials. Reject invalid or empty inputs.
    return false;
}
