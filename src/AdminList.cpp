#include "AdminList.h"

// Generic storage and lifetime are inherited from LinkedList<Admin>.
AdminList::AdminList() = default;
AdminList::~AdminList() = default;
const AdminNode* AdminList::getHead() const { return LinkedList<Admin>::getHead(); }
bool AdminList::isEmpty() const { return LinkedList<Admin>::isEmpty(); }
int AdminList::size() const { return static_cast<int>(LinkedList<Admin>::size()); }
void AdminList::clear() { LinkedList<Admin>::clear(); }

// TODOs below are assigned to member 4.
bool AdminList::addAdmin(const Admin& /*value*/) {
    // TODO: validate ID and insert using inherited list operations.
    return false;
}

Admin* AdminList::searchAdmin(const std::string& /*id*/) {
    // TODO: search for an entity by ID.
    return nullptr;
}

const Admin* AdminList::searchAdmin(const std::string& /*id*/) const {
    // TODO: implement const search by ID.
    return nullptr;
}

bool AdminList::updateAdmin(const std::string& /*id*/, const Admin& /*replacement*/) {
    // TODO: update matching entity without changing its ID.
    return false;
}

bool AdminList::deleteAdmin(const std::string& /*id*/) {
    // TODO: remove matching entity.
    return false;
}

Admin* AdminList::searchByUsername(const std::string& /*username*/) {
    // TODO: search for username.
    return nullptr;
}

const Admin* AdminList::searchByUsername(const std::string& /*username*/) const {
    // TODO: implement const username search.
    return nullptr;
}
