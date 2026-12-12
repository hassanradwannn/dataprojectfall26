#include "Orders.h"

Orders::Orders(const std::string& orderID, const std::string& customerID, const std::string& productID, const std::string& productName, const std::string& brand, int quantity, double unitPrice, const std::string& orderDate, int returnedQuantity)
    : orderID(orderID), customerID(customerID), productID(productID), productName(productName), brand(brand), quantity(quantity), unitPrice(unitPrice), orderDate(orderDate), returnedQuantity(returnedQuantity) {}

const std::string& Orders::getOrderID() const { return orderID; }
void Orders::setOrderID(const std::string& value) { orderID = value; }
const std::string& Orders::getCustomerID() const { return customerID; }
void Orders::setCustomerID(const std::string& value) { customerID = value; }
const std::string& Orders::getProductID() const { return productID; }
void Orders::setProductID(const std::string& value) { productID = value; }
const std::string& Orders::getProductName() const { return productName; }
void Orders::setProductName(const std::string& value) { productName = value; }
const std::string& Orders::getBrand() const { return brand; }
void Orders::setBrand(const std::string& value) { brand = value; }
int Orders::getQuantity() const { return quantity; }
void Orders::setQuantity(int value) { quantity = value; }
double Orders::getUnitPrice() const { return unitPrice; }
void Orders::setUnitPrice(double value) { unitPrice = value; }
const std::string& Orders::getOrderDate() const { return orderDate; }
void Orders::setOrderDate(const std::string& value) { orderDate = value; }
int Orders::getReturnedQuantity() const { return returnedQuantity; }
void Orders::setReturnedQuantity(int value) { returnedQuantity = value; }

int Orders::remainingReturnableQuantity() const {
    return quantity - returnedQuantity;
}
double Orders::getOriginalTotal() const {
    return quantity * unitPrice;
}
void Orders::displayReceipt() const {
    // TODO(member 3): print purchase-time snapshot, original total and returns.
}
