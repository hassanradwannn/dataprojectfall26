#ifndef CUSTOMERLIST_H
#define CUSTOMERLIST_H

#include "CustomerNode.h"

// Member-owned specialization: inherit generic operations; implement domain methods.
class CustomerList : protected LinkedList<Customer> {
public:
    CustomerList();
    ~CustomerList();
    CustomerList(const CustomerList&) = delete;
    CustomerList& operator=(const CustomerList&) = delete;

    // Read-only traversal for FileManager. Do not mutate nodes via this pointer.
    const CustomerNode* getHead() const;
    bool isEmpty() const;
    int size() const;
    void clear();

    // Return false for empty or duplicate IDs. Domain validation belongs to callers.
    bool addCustomer(const Customer& value);
    Customer* searchCustomer(const std::string& id);
    const Customer* searchCustomer(const std::string& id) const;
    // The replacement must retain the existing ID. Search results are borrowed.
    bool updateCustomer(const std::string& id, const Customer& replacement);
    bool deleteCustomer(const std::string& id);
    // Find username; registration must enforce uniqueness.
    Customer* searchByUsername(const std::string& username);
    // Read-only username lookup.
    const Customer* searchByUsername(const std::string& username) const;
};

#endif
