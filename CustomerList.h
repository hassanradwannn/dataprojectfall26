#ifndef CUSTOMERLIST_H
#define CUSTOMERLIST_H

#include "Customer.h"
#include "LinkedList.h"

class CustomerList : protected LinkedList<Customer> {
public:
    const LinkedListNode<Customer>* getHead() const;
    bool isEmpty() const;
    int size() const;
    void clear();

    bool addCustomer(const Customer& item);
    const Customer* searchCustomer(const std::string& id) const;
    bool updateCustomer(const std::string& id, const Customer& updated);
    bool deleteCustomer(const std::string& id);
    const Customer* searchByUsername(const std::string& username) const;
};

#endif
