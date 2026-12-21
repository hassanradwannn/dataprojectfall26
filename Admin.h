#ifndef ADMIN_H
#define ADMIN_H

#include <string>

class Admin {
private:
    std::string adminID;
    std::string username;
    std::string password;

public:
    Admin();
    Admin(std::string id, std::string username, std::string password);

    std::string getAdminID() const;
    std::string getUsername() const;
    std::string getPassword() const;

    void setAdminID(const std::string& id);
    void setUsername(const std::string& username);
    void setPassword(const std::string& password);

    bool checkCredentials(const std::string& user, const std::string& pass) const;
    void display() const;
};

#endif
