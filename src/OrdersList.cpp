#include "OrdersList.h"

// Generic storage and lifetime are inherited from LinkedList<Orders>.
OrdersList::OrdersList() = default;
OrdersList::~OrdersList() = default;
const OrdersNode* OrdersList::getHead() const { return LinkedList<Orders>::getHead(); }
bool OrdersList::isEmpty() const { return LinkedList<Orders>::isEmpty(); }
int OrdersList::size() const { return static_cast<int>(LinkedList<Orders>::size()); }
void OrdersList::clear() { LinkedList<Orders>::clear(); }

// TODOs below are assigned to member 3.
bool OrdersList::addOrders(const Orders& /*value*/) {
    // TODO: validate ID and insert using inherited list operations.
    return false;
}

Orders* OrdersList::searchOrders(const std::string& /*id*/) {
    // TODO: search for an entity by ID.
    return nullptr;
}

const Orders* OrdersList::searchOrders(const std::string& /*id*/) const {
    // TODO: implement const search by ID.
    return nullptr;
}

bool OrdersList::updateOrders(const std::string& /*id*/, const Orders& /*replacement*/) {
    // TODO: update matching entity without changing its ID.
    return false;
}

bool OrdersList::deleteOrders(const std::string& /*id*/) {
    // TODO: remove matching entity.
    return false;
}

int OrdersList::countOrdersForCustomer(const std::string& /*customerID*/) const {
    // TODO: count orders belonging to customer.
    return 0;
}

void OrdersList::displayReceiptsForCustomer(const std::string& /*customerID*/) const {
    // TODO: display only matching customer's receipts.
}

void OrdersList::displayHistoryForCustomer(const std::string& /*customerID*/) const {
    // TODO: display only matching customer's history.
}

bool OrdersList::hasOutstandingReturns(const std::string& /*productID*/) const {
    // TODO: check for orders with remaining returnable quantity.
    return true; // fail closed until implemented
}

bool OrdersList::referencesProduct(const std::string& /*productID*/) const {
    // TODO: check historical product references.
    return true; // fail closed until implemented
}
