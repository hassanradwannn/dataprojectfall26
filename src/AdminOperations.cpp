#include "StoreSystem.h"
#include "DateValidator.h"

bool StoreSystem::loginAdmin(const std::string&, const std::string&) {
    // TODO(member 4): authenticate administrator; clear customer session.
    return false;
}
std::string StoreSystem::generateProductID() const {
    // TODO(member 4): highest suffix + 1; start at P0701.
    // Include historical order product IDs to avoid reusing an old product identity.
    return std::string();
}
void StoreSystem::showAdminProducts() const {
    // TODO(member 4): require administrator session; display all products.
}
bool StoreSystem::addProduct(const std::string&, const std::string&, double, int, const std::string&) {
    // TODO(member 4): require admin, validate text/brand/price/stock/expiry,
    // generate unique ID, insert and save products.txt.
    return false;
}
bool StoreSystem::adjustProduct(const std::string&, const Product&) {
    // TODO(member 4): require admin, validate replacement, keep original ID, save.
    return false;
}
bool StoreSystem::deleteProduct(const std::string&) {
    // TODO(member 4): require admin; block deletion if an outstanding return exists.
    // Preserve order history and save products.txt only after valid deletion.
    return false;
}
void StoreSystem::showLowStockReport(int) const {
    // TODO(member 4): require admin, validate threshold >= 0, report stock < threshold.
}
void StoreSystem::showCustomerOrderReport(const std::string&) const {
    // TODO(member 4): require admin, find customer, count matching order records.
}
void StoreSystem::adminPortal() {
    // TODO(member 4): administrator login / back.
}
void StoreSystem::adminDashboard() {
    // TODO(member 4): display, add, adjust, delete, low stock, customer report, logout.
}
