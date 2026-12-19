#include "Product.h"
#include <iostream>
#include <iomanip>

Product::Product() {
    productID = "";
    name = "";
    brand = "";
    price = 0.0;
    stockQuantity = 0;
    expiryDate = "";
}

Product::Product(string id, string name, string brand,
                 double price, int stock, string expiryDate) {

    productID = id;
    this->name = name;
    this->brand = brand;
    this->expiryDate = expiryDate;

    setPrice(price);
    setStockQuantity(stock);
}

string Product::getProductID() const { return productID; }
string Product::getName() const { return name; }
string Product::getBrand() const { return brand; }
double Product::getPrice() const { return price; }
int    Product::getStockQuantity() const { return stockQuantity; }
string Product::getExpiryDate() const { return expiryDate; }

void Product::setProductID(const string& id) { productID = id; }
void Product::setName(const string& n) { name = n; }
void Product::setBrand(const string& b) { brand = b; }
void Product::setExpiryDate(const string& date) { expiryDate = date; }

bool Product::setPrice(double p) {
    if (p < 0) return false;      
    price = p;
    return true;
}

bool Product::setStockQuantity(int s) {
    if (s < 0) return false;      
    stockQuantity = s;
    return true;
}

bool Product::hasStock(int requestedQuantity) const {
    return requestedQuantity > 0 && requestedQuantity <= stockQuantity;
}

void Product::display() const {
    cout << left
         << setw(8)  << productID
         << setw(20) << name
         << setw(16) << brand
         << setw(10) << fixed << setprecision(2) << price
         << setw(8)  << stockQuantity
         << expiryDate << endl;
}
