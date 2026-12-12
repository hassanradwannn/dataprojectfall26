#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>

// Member 2: entity data and operations.
class Customer {
private:
    std::string customerID{};
    std::string name{};
    std::string username{};
    std::string password{};

public:
    Customer() = default;
    Customer(const std::string& customerID, const std::string& name, const std::string& username, const std::string& password);

    const std::string& getCustomerID() const;
    void setCustomerID(const std::string& value);
    const std::string& getName() const;
    void setName(const std::string& value);
    const std::string& getUsername() const;
    void setUsername(const std::string& value);
    const std::string& getPassword() const;
    void setPassword(const std::string& value);

    bool validateCredentials(const std::string& enteredUsername, const std::string& enteredPassword) const;
};

#endif
