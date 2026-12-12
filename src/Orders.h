#ifndef ORDERS_H
#define ORDERS_H

#include <string>

// Member 3: entity data and operations.
class Orders {
private:
    std::string orderID{};
    std::string customerID{};
    std::string productID{};
    std::string productName{};
    std::string brand{};
    int quantity = 0;
    double unitPrice = 0.0;
    std::string orderDate{};
    int returnedQuantity = 0;

public:
    Orders() = default;
    Orders(const std::string& orderID, const std::string& customerID, const std::string& productID, const std::string& productName, const std::string& brand, int quantity, double unitPrice, const std::string& orderDate, int returnedQuantity);

    const std::string& getOrderID() const;
    void setOrderID(const std::string& value);
    const std::string& getCustomerID() const;
    void setCustomerID(const std::string& value);
    const std::string& getProductID() const;
    void setProductID(const std::string& value);
    const std::string& getProductName() const;
    void setProductName(const std::string& value);
    const std::string& getBrand() const;
    void setBrand(const std::string& value);
    int getQuantity() const;
    void setQuantity(int value);
    double getUnitPrice() const;
    void setUnitPrice(double value);
    const std::string& getOrderDate() const;
    void setOrderDate(const std::string& value);
    int getReturnedQuantity() const;
    void setReturnedQuantity(int value);

    int remainingReturnableQuantity() const;
    double getOriginalTotal() const;
    void displayReceipt() const;
};

#endif
