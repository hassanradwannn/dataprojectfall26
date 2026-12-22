#include "AdminList.h"

const LinkedListNode<Admin>* AdminList::getHead() const { return LinkedList<Admin>::getHead(); }
bool AdminList::isEmpty() const { return LinkedList<Admin>::isEmpty(); }
int AdminList::size() const { return static_cast<int>(LinkedList<Admin>::size()); }
void AdminList::clear() { LinkedList<Admin>::clear(); }

bool AdminList::addAdmin(const Admin& item) {
    if (item.getAdminID().empty() || searchAdmin(item.getAdminID()) != nullptr) {
        return false;
    }
    pushBack(item);
    return true;
}

const Admin* AdminList::searchAdmin(const std::string& id) const {
    if (id.empty()) {
        return nullptr;
    }
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getAdminID() == id) {
            return &cur->data;
        }
    }
    return nullptr;
}

bool AdminList::updateAdmin(const std::string& id, const Admin& updated) {
    if (id.empty() || updated.getAdminID() != id) {
        return false;
    }
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getAdminID() == id) {
            cur->data = updated;
            return true;
        }
    }
    return false;
}

bool AdminList::deleteAdmin(const std::string& id) {
    if (id.empty()) {
        return false;
    }
    Node* prev = nullptr;
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.getAdminID() == id) {
            unlink(prev, cur);
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

const Admin* AdminList::searchByUsername(const std::string& username) const {
    if (username.empty()) {
        return nullptr;
    }
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getUsername() == username) {
            return &cur->data;
        }
    }
    return nullptr;
}
