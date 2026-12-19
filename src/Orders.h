#ifndef ORDERS_H
#define ORDERS_H

#include <string>
using namespace std;


class Orders {
private:
    string orderID;       
    string customerID;   
    string productID;     
    string productName;   
    string brand;         
    int    quantity;     
    double unitPrice;     
    string orderDate;     
    int    returnedQuantity; 

public:
    Orders();
    Orders(string orderID, string customerID, string productID,
           string productName, string brand, int quantity,
           double unitPrice, string orderDate, int returnedQuantity = 0);

    string getOrderID() const;
    string getCustomerID() const;
    string getProductID() const;
    string getProductName() const;
    string getBrand() const;
    int    getQuantity() const;
    double getUnitPrice() const;
    string getOrderDate() const;
    int    getReturnedQuantity() const;

    void setOrderID(const string& id);
    void setCustomerID(const string& id);
    void setProductID(const string& id);
    void setProductName(const string& name);
    void setBrand(const string& brand);
    bool setQuantity(int quantity);             
    bool setUnitPrice(double price);             
    void setOrderDate(const string& date);
    bool setReturnedQuantity(int returned);     

    int    getRemainingReturnable() const;  
    double getTotal() const;                
    bool   returnItems(int qty);             
    void   displayReceipt() const;
};

#endif

