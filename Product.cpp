#include "Product.h"
#include "DateValidator.h"

#include <iomanip>
#include <iostream>

Product::Product()
    : productID(""),
      name(""),
      brand(""),
      price(0.0),
      stockQuantity(0),
      expiryDate("") {}

Product::Product(std::string id, std::string name, std::string brand,
                 double price, int stock, std::string expiryDate)
    : productID(std::move(id)),
      name(std::move(name)),
      brand(std::move(brand)),
      price(0.0),
      stockQuantity(0),
      expiryDate(std::move(expiryDate)) {
    setPrice(price);
    setStockQuantity(stock);
}

std::string Product::getProductID() const { return productID; }
std::string Product::getName() const { return name; }
std::string Product::getBrand() const { return brand; }
double Product::getPrice() const { return price; }
int Product::getStockQuantity() const { return stockQuantity; }
std::string Product::getExpiryDate() const { return expiryDate; }

void Product::setProductID(const std::string& id) { productID = id; }
void Product::setName(const std::string& n) { name = n; }
void Product::setBrand(const std::string& b) { brand = b; }
void Product::setExpiryDate(const std::string& date) { expiryDate = date; }

bool Product::setPrice(double p) {
    if (p < 0.0) {
        return false;
    }
    price = p;
    return true;
}

bool Product::setStockQuantity(int s) {
    if (s < 0) {
        return false;
    }
    stockQuantity = s;
    return true;
}

bool Product::hasStock(int requestedQuantity) const {
    return requestedQuantity > 0 && requestedQuantity <= stockQuantity;
}

void Product::display() const {
    const std::string status = DateValidator::isExpired(expiryDate) ? "[EXPIRED]" : "Valid";

    std::cout << std::left
              << std::setw(8)  << productID
              << std::setw(24) << name
              << std::setw(18) << brand
              << std::right << std::setw(8) << std::fixed << std::setprecision(2) << price << " EGP"
              << std::setw(7)  << stockQuantity
              << "   " << std::left << std::setw(12) << expiryDate
              << status << '\n';
}
