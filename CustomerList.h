#ifndef CUSTOMERLIST_H
#define CUSTOMERLIST_H

#include "CustomerNode.h"

class CustomerList : protected LinkedList<Customer> {
public:
    CustomerList();
    ~CustomerList();
    CustomerList(const CustomerList&) = delete;
    CustomerList& operator=(const CustomerList&) = delete;

    const CustomerNode* getHead() const;
    bool isEmpty() const;
    int size() const;
    void clear();

    bool addCustomer(const Customer& value);
    Customer* searchCustomer(const std::string& id);
    const Customer* searchCustomer(const std::string& id) const;
    bool updateCustomer(const std::string& id, const Customer& replacement);
    bool deleteCustomer(const std::string& id);
    Customer* searchByUsername(const std::string& username);
    const Customer* searchByUsername(const std::string& username) const;
};

#endif
