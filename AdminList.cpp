#include "AdminList.h"

// Generic storage and lifetime are inherited from LinkedList<Admin>.
AdminList::AdminList() = default;
AdminList::~AdminList() = default;
const AdminNode* AdminList::getHead() const { return LinkedList<Admin>::getHead(); }
bool AdminList::isEmpty() const { return LinkedList<Admin>::isEmpty(); }
int AdminList::size() const { return static_cast<int>(LinkedList<Admin>::size()); }
void AdminList::clear() { LinkedList<Admin>::clear(); }

bool AdminList::addAdmin(const Admin& value) {
    if (value.getAdminID().empty() || searchAdmin(value.getAdminID()) != nullptr) {
        return false;
    }
    pushBack(value);
    return true;
}

Admin* AdminList::searchAdmin(const std::string& id) {
    if (id.empty()) {
        return nullptr;
    }
    return findIf([&](const Admin& admin) {
        return admin.getAdminID() == id;
    });
}

const Admin* AdminList::searchAdmin(const std::string& id) const {
    if (id.empty()) {
        return nullptr;
    }
    return findIf([&](const Admin& admin) {
        return admin.getAdminID() == id;
    });
}

bool AdminList::updateAdmin(const std::string& id, const Admin& replacement) {
    if (id.empty() || replacement.getAdminID() != id) {
        return false;
    }
    return updateIf([&](const Admin& admin) {
        return admin.getAdminID() == id;
    }, replacement);
}

bool AdminList::deleteAdmin(const std::string& id) {
    if (id.empty()) {
        return false;
    }
    return removeIf([&](const Admin& admin) {
        return admin.getAdminID() == id;
    });
}

Admin* AdminList::searchByUsername(const std::string& username) {
    if (username.empty()) {
        return nullptr;
    }
    return findIf([&](const Admin& admin) {
        return admin.getUsername() == username;
    });
}

const Admin* AdminList::searchByUsername(const std::string& username) const {
    if (username.empty()) {
        return nullptr;
    }
    return findIf([&](const Admin& admin) {
        return admin.getUsername() == username;
    });
}
