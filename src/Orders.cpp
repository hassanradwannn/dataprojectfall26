#include "Orders.h"
#include <iostream>
#include <iomanip>

Orders::Orders() {
    orderID = "";
    customerID = "";
    productID = "";
    productName = "";
    brand = "";
    quantity = 0;
    unitPrice = 0.0;
    orderDate = "";
    returnedQuantity = 0;
}

Orders::Orders(string orderID, string customerID, string productID,
               string productName, string brand, int quantity,
               double unitPrice, string orderDate, int returnedQuantity) {

    this->orderID = orderID;
    this->customerID = customerID;
    this->productID = productID;
    this->productName = productName;
    this->brand = brand;
    this->orderDate = orderDate;

    setQuantity(quantity);
    setUnitPrice(unitPrice);
    setReturnedQuantity(returnedQuantity);
}

string Orders::getOrderID() const { return orderID; }
string Orders::getCustomerID() const { return customerID; }
string Orders::getProductID() const { return productID; }
string Orders::getProductName() const { return productName; }
string Orders::getBrand() const { return brand; }
int    Orders::getQuantity() const { return quantity; }
double Orders::getUnitPrice() const { return unitPrice; }
string Orders::getOrderDate() const { return orderDate; }
int    Orders::getReturnedQuantity() const { return returnedQuantity; }

void Orders::setOrderID(const string& id) { orderID = id; }
void Orders::setCustomerID(const string& id) { customerID = id; }
void Orders::setProductID(const string& id) { productID = id; }
void Orders::setProductName(const string& n) { productName = n; }
void Orders::setBrand(const string& b) { brand = b; }
void Orders::setOrderDate(const string& d) { orderDate = d; }

bool Orders::setQuantity(int q) {
    if (q <= 0) return false;
    quantity = q;
    return true;
}

bool Orders::setUnitPrice(double p) {
    if (p < 0) return false;
    unitPrice = p;
    return true;
}

bool Orders::setReturnedQuantity(int r) {
    if (r < 0 || r > quantity) return false;
    returnedQuantity = r;
    return true;
}

int Orders::getRemainingReturnable() const {
    return quantity - returnedQuantity;
}

double Orders::getTotal() const {
    return quantity * unitPrice;
}

bool Orders::returnItems(int qty) {
    if (qty <= 0 || qty > getRemainingReturnable()) return false;
    returnedQuantity += qty;
    return true;
}

void Orders::displayReceipt() const {
    cout << "-----------------------------------\n";
    cout << "Order ID   : " << orderID << "\n";
    cout << "Date       : " << orderDate << "\n";
    cout << "Customer   : " << customerID << "\n";
    cout << "Product    : " << productName << " (" << brand << ")\n";
    cout << "Quantity   : " << quantity << "\n";
    cout << "Unit price : " << fixed << setprecision(2) << unitPrice << " EGP\n";
    cout << "Total      : " << getTotal() << " EGP\n";
    if (returnedQuantity > 0)
        cout << "Returned   : " << returnedQuantity << "\n";
    cout << "-----------------------------------\n";
}
