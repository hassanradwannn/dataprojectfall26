#include "Product.h"

Product::Product(const std::string& productID, const std::string& name, const std::string& brand, double price, int stockQuantity, const std::string& expiryDate)
    : productID(productID), name(name), brand(brand), price(price), stockQuantity(stockQuantity), expiryDate(expiryDate) {}

const std::string& Product::getProductID() const { return productID; }
void Product::setProductID(const std::string& value) { productID = value; }
const std::string& Product::getName() const { return name; }
void Product::setName(const std::string& value) { name = value; }
const std::string& Product::getBrand() const { return brand; }
void Product::setBrand(const std::string& value) { brand = value; }
double Product::getPrice() const { return price; }
void Product::setPrice(double value) { price = value; }
int Product::getStockQuantity() const { return stockQuantity; }
void Product::setStockQuantity(int value) { stockQuantity = value; }
const std::string& Product::getExpiryDate() const { return expiryDate; }
void Product::setExpiryDate(const std::string& value) { expiryDate = value; }

bool Product::hasStock(int requestedQuantity) const {
    return requestedQuantity > 0 && requestedQuantity <= stockQuantity;
}
void Product::display() const {
    // TODO(member 1): display product details and expiry status.
}
