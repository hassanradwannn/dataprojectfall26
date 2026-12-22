#include "CustomerList.h"

const LinkedListNode<Customer>* CustomerList::getHead() const { return LinkedList<Customer>::getHead(); }
bool CustomerList::isEmpty() const { return LinkedList<Customer>::isEmpty(); }
int CustomerList::size() const { return static_cast<int>(LinkedList<Customer>::size()); }
void CustomerList::clear() { LinkedList<Customer>::clear(); }

bool CustomerList::addCustomer(const Customer& item) {
    if (item.getCustomerID().empty() || searchCustomer(item.getCustomerID()) != nullptr) {
        return false;
    }
    pushBack(item);
    return true;
}

const Customer* CustomerList::searchCustomer(const std::string& id) const {
    if (id.empty()) {
        return nullptr;
    }
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getCustomerID() == id) {
            return &cur->data;
        }
    }
    return nullptr;
}

bool CustomerList::updateCustomer(const std::string& id, const Customer& updated) {
    if (id.empty() || updated.getCustomerID() != id) {
        return false;
    }
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getCustomerID() == id) {
            cur->data = updated;
            return true;
        }
    }
    return false;
}

bool CustomerList::deleteCustomer(const std::string& id) {
    if (id.empty()) {
        return false;
    }
    Node* prev = nullptr;
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.getCustomerID() == id) {
            unlink(prev, cur);
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

const Customer* CustomerList::searchByUsername(const std::string& username) const {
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
