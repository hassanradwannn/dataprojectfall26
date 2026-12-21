#include "Orders.h"

#include <iomanip>
#include <iostream>

Orders::Orders()
    : orderID(""),
      customerID(""),
      productID(""),
      productName(""),
      brand(""),
      quantity(0),
      unitPrice(0.0),
      orderDate(""),
      returnedQuantity(0) {}

Orders::Orders(std::string orderID, std::string customerID, std::string productID,
               std::string productName, std::string brand, int quantity,
               double unitPrice, std::string orderDate, int returnedQuantity)
    : orderID(std::move(orderID)),
      customerID(std::move(customerID)),
      productID(std::move(productID)),
      productName(std::move(productName)),
      brand(std::move(brand)),
      quantity(0),
      unitPrice(0.0),
      orderDate(std::move(orderDate)),
      returnedQuantity(0) {
    setQuantity(quantity);
    setUnitPrice(unitPrice);
    setReturnedQuantity(returnedQuantity);
}

std::string Orders::getOrderID() const { return orderID; }
std::string Orders::getCustomerID() const { return customerID; }
std::string Orders::getProductID() const { return productID; }
std::string Orders::getProductName() const { return productName; }
std::string Orders::getBrand() const { return brand; }
int Orders::getQuantity() const { return quantity; }
double Orders::getUnitPrice() const { return unitPrice; }
std::string Orders::getOrderDate() const { return orderDate; }
int Orders::getReturnedQuantity() const { return returnedQuantity; }

void Orders::setOrderID(const std::string& id) { orderID = id; }
void Orders::setCustomerID(const std::string& id) { customerID = id; }
void Orders::setProductID(const std::string& id) { productID = id; }
void Orders::setProductName(const std::string& n) { productName = n; }
void Orders::setBrand(const std::string& b) { brand = b; }
void Orders::setOrderDate(const std::string& d) { orderDate = d; }

bool Orders::setQuantity(int q) {
    if (q <= 0) {
        return false;
    }
    quantity = q;
    return true;
}

bool Orders::setUnitPrice(double p) {
    if (p < 0.0) {
        return false;
    }
    unitPrice = p;
    return true;
}

bool Orders::setReturnedQuantity(int r) {
    if (r < 0 || r > quantity) {
        return false;
    }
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
    if (qty <= 0 || qty > getRemainingReturnable()) {
        return false;
    }
    returnedQuantity += qty;
    return true;
}

void Orders::displayReceipt() const {
    const int remainingQty = getRemainingReturnable();
    const double originalTotal = getTotal();
    const double refundedAmount = returnedQuantity * unitPrice;
    const double netTotal = remainingQty * unitPrice;

    std::cout << "--------------------------------------------------\n"
              << "  Order ID     : " << orderID << "    Date: " << orderDate << '\n'
              << "  Customer ID  : " << customerID << '\n'
              << "  Product      : " << productName << " (" << brand << ") [" << productID << "]\n"
              << std::fixed << std::setprecision(2)
              << "  Unit Price   : " << unitPrice << " EGP\n"
              << "  Purchased Qty: " << quantity
              << "   | Total          : " << originalTotal << " EGP\n"
              << "  Returned Qty : " << returnedQuantity
              << "   | Refunded       : " << refundedAmount << " EGP\n"
              << "  Returnable   : " << remainingQty
              << "   | Net Total      : " << netTotal << " EGP\n"
              << "--------------------------------------------------\n";
}
