#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
using namespace std;

class Customer {
private:
   string customerID;  
    string name;        
    string username;   
    string password;  

public:
    Customer();
    Customer(string id, string name, string username, string password);

    string getCustomerID() const;
    string getName() const;
    string getUsername() const;

    void setCustomerID(const string& id);
    void setName(const string& name);
    void setUsername(const string& username);
    void setPassword(const string& password);

    bool checkCredentials(const string& user, const string& pass) const;
    void display() const;
};

#endif
