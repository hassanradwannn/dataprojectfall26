#ifndef ORDERSLIST_H
#define ORDERSLIST_H

#include "OrdersNode.h"

class OrdersList : protected LinkedList<Orders> {
public:
    OrdersList();
    ~OrdersList();
    OrdersList(const OrdersList&) = delete;
    OrdersList& operator=(const OrdersList&) = delete;

    const OrdersNode* getHead() const;
    bool isEmpty() const;
    int size() const;
    void clear();

    bool addOrders(const Orders& value);
    Orders* searchOrders(const std::string& id);
    const Orders* searchOrders(const std::string& id) const;
    bool updateOrders(const std::string& id, const Orders& replacement);
    bool deleteOrders(const std::string& id);
    int countOrdersForCustomer(const std::string& customerID) const;
    void displayReceiptsForCustomer(const std::string& customerID) const;
    void displayHistoryForCustomer(const std::string& customerID) const;
    bool hasOutstandingReturns(const std::string& productID) const;
    bool referencesProduct(const std::string& productID) const;
};

#endif
