#include "CustomerList.h"

// Generic storage and lifetime are inherited from LinkedList<Customer>.
CustomerList::CustomerList() = default;
CustomerList::~CustomerList() = default;
const CustomerNode* CustomerList::getHead() const { return LinkedList<Customer>::getHead(); }
bool CustomerList::isEmpty() const { return LinkedList<Customer>::isEmpty(); }
int CustomerList::size() const { return static_cast<int>(LinkedList<Customer>::size()); }
void CustomerList::clear() { LinkedList<Customer>::clear(); }

// TODOs below are assigned to member 2.
bool CustomerList::addCustomer(const Customer& /*value*/) {
    // TODO: validate ID and insert using inherited list operations.
    return false;
}

Customer* CustomerList::searchCustomer(const std::string& /*id*/) {
    // TODO: search for an entity by ID.
    return nullptr;
}

const Customer* CustomerList::searchCustomer(const std::string& /*id*/) const {
    // TODO: implement const search by ID.
    return nullptr;
}

bool CustomerList::updateCustomer(const std::string& /*id*/, const Customer& /*replacement*/) {
    // TODO: update matching entity without changing its ID.
    return false;
}

bool CustomerList::deleteCustomer(const std::string& /*id*/) {
    // TODO: remove matching entity.
    return false;
}

Customer* CustomerList::searchByUsername(const std::string& /*username*/) {
    // TODO: search for username.
    return nullptr;
}

const Customer* CustomerList::searchByUsername(const std::string& /*username*/) const {
    // TODO: implement const username search.
    return nullptr;
}
