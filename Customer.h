#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>

class Customer {
private:
    std::string customerID;
    std::string name;
    std::string username;
    std::string password;

public:
    Customer();
    Customer(std::string id, std::string name, std::string username, std::string password);

    std::string getCustomerID() const;
    std::string getName() const;
    std::string getUsername() const;
    std::string getPassword() const;

    void setCustomerID(const std::string& id);
    void setName(const std::string& name);
    void setUsername(const std::string& username);
    void setPassword(const std::string& password);

    bool checkCredentials(const std::string& user, const std::string& pass) const;
    void display() const;
};

#endif
