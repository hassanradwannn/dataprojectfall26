#ifndef ADMINLIST_H
#define ADMINLIST_H

#include "AdminNode.h"

// Member-owned specialization: inherit generic operations; implement domain methods.
class AdminList : protected LinkedList<Admin> {
public:
    AdminList();
    ~AdminList();
    AdminList(const AdminList&) = delete;
    AdminList& operator=(const AdminList&) = delete;

    // Read-only traversal for FileManager. Do not mutate nodes via this pointer.
    const AdminNode* getHead() const;
    bool isEmpty() const;
    int size() const;
    void clear();

    // Return false for empty or duplicate IDs. Domain validation belongs to callers.
    bool addAdmin(const Admin& value);
    Admin* searchAdmin(const std::string& id);
    const Admin* searchAdmin(const std::string& id) const;
    // The replacement must retain the existing ID. Search results are borrowed.
    bool updateAdmin(const std::string& id, const Admin& replacement);
    bool deleteAdmin(const std::string& id);
    // Find administrator by username.
    Admin* searchByUsername(const std::string& username);
    // Read-only username lookup.
    const Admin* searchByUsername(const std::string& username) const;
};

#endif
