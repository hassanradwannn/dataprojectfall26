#include "CustomerList.h"

// Generic storage and lifetime are inherited from LinkedList<Customer>.
CustomerList::CustomerList() = default;
CustomerList::~CustomerList() = default;
const CustomerNode* CustomerList::getHead() const { return LinkedList<Customer>::getHead(); }
bool CustomerList::isEmpty() const { return LinkedList<Customer>::isEmpty(); }
int CustomerList::size() const { return static_cast<int>(LinkedList<Customer>::size()); }
void CustomerList::clear() { LinkedList<Customer>::clear(); }

bool CustomerList::addCustomer(const Customer& value) {
    if (value.getCustomerID().empty() || searchCustomer(value.getCustomerID()) != nullptr) {
        return false;
    }
    pushBack(value);
    return true;
}

Customer* CustomerList::searchCustomer(const std::string& id) {
    if (id.empty()) {
        return nullptr;
    }
    return findIf([&](const Customer& customer) {
        return customer.getCustomerID() == id;
    });
}

const Customer* CustomerList::searchCustomer(const std::string& id) const {
    if (id.empty()) {
        return nullptr;
    }
    return findIf([&](const Customer& customer) {
        return customer.getCustomerID() == id;
    });
}

bool CustomerList::updateCustomer(const std::string& id, const Customer& replacement) {
    if (id.empty() || replacement.getCustomerID() != id) {
        return false;
    }
    return updateIf([&](const Customer& customer) {
        return customer.getCustomerID() == id;
    }, replacement);
}

bool CustomerList::deleteCustomer(const std::string& id) {
    if (id.empty()) {
        return false;
    }
    return removeIf([&](const Customer& customer) {
        return customer.getCustomerID() == id;
    });
}

Customer* CustomerList::searchByUsername(const std::string& username) {
    if (username.empty()) {
        return nullptr;
    }
    return findIf([&](const Customer& customer) {
        return customer.getUsername() == username;
    });
}

const Customer* CustomerList::searchByUsername(const std::string& username) const {
    if (username.empty()) {
        return nullptr;
    }
    return findIf([&](const Customer& customer) {
        return customer.getUsername() == username;
    });
}
