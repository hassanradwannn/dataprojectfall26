#include "StoreSystem.h"
#include "DateValidator.h"

std::string StoreSystem::generateOrderID() const {
    // TODO(member 3): highest numeric suffix + 1; start at O0001.
    return std::string();
}
bool StoreSystem::buyProduct(const std::string&, int) {
    // TODO(member 3): require customer session, find product, check positive quantity,
    // stock and DateValidator::isExpired BEFORE creating an order or changing stock.
    // Store purchase-time name, brand, price and date; save both affected files.
    // Handle failed inserts/saves without reporting success or losing consistency.
    return false;
}
bool StoreSystem::returnProduct(const std::string&, int) {
    // TODO(member 3): require session, find order, verify ownership and remaining
    // returnable quantity; find original product; update stock and returnedQuantity.
    // Save both affected files and handle errors. Do not create a new purchase record.
    return false;
}
void StoreSystem::showMyReceipts() const {
    // TODO(member 3): require customer session; display only matching orders.
}
void StoreSystem::showMyOrderHistory() const {
    // TODO(member 3): require customer session; display only matching orders.
}
