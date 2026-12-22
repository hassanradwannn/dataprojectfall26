#ifndef ADMINLIST_H
#define ADMINLIST_H

#include "Admin.h"
#include "LinkedList.h"

class AdminList : protected LinkedList<Admin> {
public:
    const LinkedListNode<Admin>* getHead() const;
    bool isEmpty() const;
    int size() const;
    void clear();

    bool addAdmin(const Admin& item);
    const Admin* searchAdmin(const std::string& id) const;
    bool updateAdmin(const std::string& id, const Admin& updated);
    bool deleteAdmin(const std::string& id);
    const Admin* searchByUsername(const std::string& username) const;
};

#endif
