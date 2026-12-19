#ifndef ADMIN_H
#define ADMIN_H

#include <string>
using namespace std;

class Admin {
private:
    string adminID;   
    string username;
    string password;  

public:
    Admin();
    Admin(string id, string username, string password);

    string getAdminID() const;
    string getUsername() const;
    string getPassword() const;

    void setAdminID(const string& id);
    void setUsername(const string& username);
    void setPassword(const string& password);

    bool checkCredentials(const string& user, const string& pass) const;
    void display() const;
};

#endif
