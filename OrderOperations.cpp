#include "StoreSystem.h"
#include "DateValidator.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

bool StoreSystem::buyProduct(const std::string& productID, int quantity) {
    if (currentCustomerID.empty()) {
        return setResult(false, "Purchase failed: please sign in as a customer first.");
    }

    if (quantity <= 0) {
        return setResult(false, "Purchase failed: quantity must be greater than zero.");
    }

    Product* product = products.searchProduct(productID);
    if (product == nullptr) {
        return setResult(false, "Purchase failed: product ID '" + productID + "' was not found.");
    }

    if (DateValidator::isExpired(product->getExpiryDate())) {
        return setResult(false, "Purchase blocked: '" + product->getName() +
                                "' expired on " + product->getExpiryDate() + ".");
    }

    if (!product->hasStock(quantity)) {
        return setResult(false, "Purchase failed: requested " + std::to_string(quantity) +
                                " unit(s), but only " + std::to_string(product->getStockQuantity()) +
                                " unit(s) are in stock.");
    }

    const std::string today = DateValidator::getCurrentDate();
    if (!DateValidator::isValidDate(today)) {
        return setResult(false, "Purchase failed: could not determine a valid system date.");
    }

    const std::string newOrderID = generateID('O', 1);
    Orders item(newOrderID,
                currentCustomerID,
                product->getProductID(),
                product->getName(),
                product->getBrand(),
                quantity,
                product->getPrice(),
                today,
                0);

    product->setStockQuantity(product->getStockQuantity() - quantity);
    if (!orders.addOrders(item)) {
        return setResult(false, "Purchase failed: could not record order.");
    }

    if (!fileManager.saveProducts(products) || !fileManager.saveOrders(orders)) {
        return setResult(false, "Purchase failed: could not save updated data to disk.");
    }

    std::ostringstream msg;
    msg << std::fixed << std::setprecision(2)
        << "Purchase successful! Order ID: " << newOrderID
        << " | Total: " << item.getTotal() << " EGP";
    return setResult(true, msg.str());
}

bool StoreSystem::returnProduct(const std::string& orderID, int quantity) {
    if (currentCustomerID.empty()) {
        return setResult(false, "Return failed: please sign in as a customer first.");
    }

    if (quantity <= 0) {
        return setResult(false, "Return failed: return quantity must be greater than zero.");
    }

    Orders* order = orders.searchOrders(orderID);
    if (order == nullptr) {
        return setResult(false, "Return failed: order ID '" + orderID + "' was not found.");
    }

    if (order->getCustomerID() != currentCustomerID) {
        return setResult(false, "Return failed: order '" + orderID + "' does not belong to your account.");
    }

    const int remaining = order->getRemainingReturnable();
    if (quantity > remaining) {
        return setResult(false, "Return failed: you can return at most " + std::to_string(remaining) +
                                " more unit(s) for order '" + orderID + "'.");
    }

    Product* product = products.searchProduct(order->getProductID());
    if (product == nullptr) {
        return setResult(false, "Return failed: original product '" + order->getProductID() +
                                "' no longer exists in inventory.");
    }

    if (!order->returnItems(quantity)) {
        return setResult(false, "Return failed: invalid return quantity.");
    }
    product->setStockQuantity(product->getStockQuantity() + quantity);

    if (!fileManager.saveProducts(products) || !fileManager.saveOrders(orders)) {
        return setResult(false, "Return failed: could not save updated data to disk.");
    }

    std::ostringstream msg;
    msg << std::fixed << std::setprecision(2)
        << "Return successful! Returned " << quantity << " unit(s) of '"
        << order->getProductName() << "' (Refund: " << (quantity * order->getUnitPrice())
        << " EGP).";
    return setResult(true, msg.str());
}

void StoreSystem::showMyReceipts() const {
    if (currentCustomerID.empty()) {
        std::cout << "Access denied: please sign in as a customer first.\n";
        return;
    }

    std::cout << "\n------------------ MY RECEIPTS -------------------\n";
    orders.displayReceiptsForCustomer(currentCustomerID);
}

void StoreSystem::showMyOrderHistory() const {
    if (currentCustomerID.empty()) {
        std::cout << "Access denied: please sign in as a customer first.\n";
        return;
    }

    std::cout << "\n---------------- MY ORDER HISTORY ----------------\n";
    orders.displayHistoryForCustomer(currentCustomerID);
}
