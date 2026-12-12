#include "StoreSystem.h"

bool StoreSystem::registerCustomer(const std::string&, const std::string&, const std::string&) {
    // TODO(member 2): validate fields, unique username, generate ID, insert, save.
    return false;
}
bool StoreSystem::loginCustomer(const std::string&, const std::string&) {
    // TODO(member 2): authenticate and set currentCustomerID; clear admin session.
    return false;
}
void StoreSystem::showCustomerProducts() const {
    // TODO(member 2): require customer session, then show available products.
}
std::string StoreSystem::generateCustomerID() const {
    // TODO(member 2): highest numeric suffix + 1; start at C0701.
    return std::string();
}
void StoreSystem::customerPortal() {
    // TODO(member 2): registration / login / back.
}
void StoreSystem::customerDashboard() {
    // TODO(member 2): browse, buy, return, receipts, history, logout.
    // Call member 3 methods instead of duplicating order logic.
}
