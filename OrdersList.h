#ifndef ORDERSLIST_H
#define ORDERSLIST_H

#include "Orders.h"
#include "LinkedList.h"

class OrdersList : protected LinkedList<Orders> {
public:
    const LinkedListNode<Orders>* getHead() const;
    bool isEmpty() const;
    int size() const;
    void clear();

    bool addOrders(const Orders& item);
    Orders* searchOrders(const std::string& id);
    bool updateOrders(const std::string& id, const Orders& updated);
    bool deleteOrders(const std::string& id);
    int countOrdersForCustomer(const std::string& customerID) const;
    void displayReceiptsForCustomer(const std::string& customerID) const;
    void displayHistoryForCustomer(const std::string& customerID) const;
    bool hasOutstandingReturns(const std::string& productID) const;
    bool referencesProduct(const std::string& productID) const;
};

#endif
