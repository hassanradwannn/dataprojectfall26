#ifndef ORDERS_H
#define ORDERS_H

#include <string>

class Orders {
private:
    std::string orderID;
    std::string customerID;
    std::string productID;
    std::string productName;
    std::string brand;
    int quantity;
    double unitPrice;
    std::string orderDate;
    int returnedQuantity;

public:
    Orders();
    Orders(std::string orderID, std::string customerID, std::string productID,
           std::string productName, std::string brand, int quantity,
           double unitPrice, std::string orderDate, int returnedQuantity = 0);

    std::string getOrderID() const;
    std::string getCustomerID() const;
    std::string getProductID() const;
    std::string getProductName() const;
    std::string getBrand() const;
    int getQuantity() const;
    double getUnitPrice() const;
    std::string getOrderDate() const;
    int getReturnedQuantity() const;

    void setOrderID(const std::string& id);
    void setCustomerID(const std::string& id);
    void setProductID(const std::string& id);
    void setProductName(const std::string& name);
    void setBrand(const std::string& brand);
    bool setQuantity(int quantity);
    bool setUnitPrice(double price);
    void setOrderDate(const std::string& date);
    bool setReturnedQuantity(int returned);

    int getRemainingReturnable() const;
    double getTotal() const;
    bool returnItems(int qty);
    void displayReceipt() const;
};

#endif
