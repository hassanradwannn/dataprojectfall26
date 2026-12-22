#ifndef ADMINLIST_H
#define ADMINLIST_H

#include "AdminNode.h"

class AdminList : protected LinkedList<Admin> {
public:
    AdminList();
    ~AdminList();
    AdminList(const AdminList&) = delete;
    AdminList& operator=(const AdminList&) = delete;

    const AdminNode* getHead() const;
    bool isEmpty() const;
    int size() const;
    void clear();

    bool addAdmin(const Admin& value);
    Admin* searchAdmin(const std::string& id);
    const Admin* searchAdmin(const std::string& id) const;
    bool updateAdmin(const std::string& id, const Admin& replacement);
    bool deleteAdmin(const std::string& id);
    Admin* searchByUsername(const std::string& username);
    const Admin* searchByUsername(const std::string& username) const;
};

#endif
