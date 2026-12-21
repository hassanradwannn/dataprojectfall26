#ifndef ORDERSLIST_H
#define ORDERSLIST_H

#include "OrdersNode.h"

// Member-owned specialization: inherit generic operations; implement domain methods.
class OrdersList : protected LinkedList<Orders> {
public:
    OrdersList();
    ~OrdersList();
    OrdersList(const OrdersList&) = delete;
    OrdersList& operator=(const OrdersList&) = delete;

    // Read-only traversal for FileManager. Do not mutate nodes via this pointer.
    const OrdersNode* getHead() const;
    bool isEmpty() const;
    int size() const;
    void clear();

    // Return false for empty or duplicate IDs. Domain validation belongs to callers.
    bool addOrders(const Orders& value);
    Orders* searchOrders(const std::string& id);
    const Orders* searchOrders(const std::string& id) const;
    // The replacement must retain the existing ID. Search results are borrowed.
    bool updateOrders(const std::string& id, const Orders& replacement);
    bool deleteOrders(const std::string& id);
    // Count matching order records, not units.
    int countOrdersForCustomer(const std::string& customerID) const;
    // Display only matching customer's receipts.
    void displayReceiptsForCustomer(const std::string& customerID) const;
    // Display only matching customer's history.
    void displayHistoryForCustomer(const std::string& customerID) const;
    // Check for remaining returnable quantity.
    bool hasOutstandingReturns(const std::string& productID) const;
    // Check historical orders before reusing a product ID.
    bool referencesProduct(const std::string& productID) const;
};

#endif
