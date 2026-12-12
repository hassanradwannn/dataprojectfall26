#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

// Member 1: entity data and operations.
class Product {
private:
    std::string productID{};
    std::string name{};
    std::string brand{};
    double price = 0.0;
    int stockQuantity = 0;
    std::string expiryDate{};

public:
    Product() = default;
    Product(const std::string& productID, const std::string& name, const std::string& brand, double price, int stockQuantity, const std::string& expiryDate);

    const std::string& getProductID() const;
    void setProductID(const std::string& value);
    const std::string& getName() const;
    void setName(const std::string& value);
    const std::string& getBrand() const;
    void setBrand(const std::string& value);
    double getPrice() const;
    void setPrice(double value);
    int getStockQuantity() const;
    void setStockQuantity(int value);
    const std::string& getExpiryDate() const;
    void setExpiryDate(const std::string& value);

    bool hasStock(int requestedQuantity) const;
    void display() const;
};

#endif
