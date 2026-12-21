#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

class Product {
private:
    std::string productID;
    std::string name;
    std::string brand;
    double price;
    int stockQuantity;
    std::string expiryDate;

public:
    Product();
    Product(std::string id, std::string name, std::string brand,
            double price, int stock, std::string expiryDate);

    std::string getProductID() const;
    std::string getName() const;
    std::string getBrand() const;
    double getPrice() const;
    int getStockQuantity() const;
    std::string getExpiryDate() const;

    void setProductID(const std::string& id);
    void setName(const std::string& name);
    void setBrand(const std::string& brand);
    bool setPrice(double price);
    bool setStockQuantity(int stock);
    void setExpiryDate(const std::string& date);

    bool hasStock(int requestedQuantity) const;
    void display() const;
};

#endif
