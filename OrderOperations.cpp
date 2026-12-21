#include "StoreSystem.h"
#include "DateValidator.h"
#include "TextIO.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

std::string StoreSystem::generateOrderID() const {
    // Order IDs start at O0001.
    int maxSuffix = 0;

    for (const OrdersNode* current = orders.getHead(); current != nullptr; current = current->next) {
        const std::string& id = current->data.getOrderID();
        if (id.size() > 1 && id[0] == 'O') {
            int suffix = 0;
            if (TextIO::parseInt(id.substr(1), suffix) && suffix > maxSuffix) {
                maxSuffix = suffix;
            }
        }
    }

    int nextSuffix = maxSuffix + 1;
    while (true) {
        std::ostringstream out;
        out << 'O' << std::setfill('0') << std::setw(4) << nextSuffix;
        const std::string candidate = out.str();
        if (orders.searchOrders(candidate) == nullptr) {
            return candidate;
        }
        ++nextSuffix;
    }
}

bool StoreSystem::buyProduct(const std::string& productID, int quantity) {
    if (currentCustomerID.empty()) {
        std::cout << "Purchase failed: please sign in as a customer first.\n";
        return false;
    }

    if (quantity <= 0) {
        std::cout << "Purchase failed: quantity must be greater than zero.\n";
        return false;
    }

    Product* product = products.searchProduct(productID);
    if (product == nullptr) {
        std::cout << "Purchase failed: product ID '" << productID << "' was not found.\n";
        return false;
    }

    // Validate expiry BEFORE modifying stock or creating an order record.
    if (DateValidator::isExpired(product->getExpiryDate())) {
        std::cout << "Purchase blocked: '" << product->getName()
                  << "' expired on " << product->getExpiryDate() << ".\n";
        return false;
    }

    if (!product->hasStock(quantity)) {
        std::cout << "Purchase failed: requested " << quantity
                  << " unit(s), but only " << product->getStockQuantity()
                  << " unit(s) are in stock.\n";
        return false;
    }

    const std::string today = DateValidator::getCurrentDate();
    if (!DateValidator::isValidDate(today)) {
        std::cout << "Purchase failed: could not determine a valid system date.\n";
        return false;
    }

    // Capture a purchase-time snapshot so receipts remain accurate even if the product changes later.
    const std::string newOrderID = generateOrderID();
    Orders newOrder(newOrderID,
                    currentCustomerID,
                    product->getProductID(),
                    product->getName(),
                    product->getBrand(),
                    quantity,
                    product->getPrice(),
                    today,
                    0);

    const int previousStock = product->getStockQuantity();
    product->setStockQuantity(previousStock - quantity);

    if (!orders.addOrders(newOrder)) {
        product->setStockQuantity(previousStock);
        std::cout << "Purchase failed: could not record order.\n";
        return false;
    }

    // Persist both affected files; roll back in-memory changes if either write fails.
    const bool savedProducts = fileManager.saveProducts(products);
    const bool savedOrders = savedProducts && fileManager.saveOrders(orders);
    if (!savedProducts || !savedOrders) {
        orders.deleteOrders(newOrderID);
        product->setStockQuantity(previousStock);
        fileManager.saveProducts(products);
        fileManager.saveOrders(orders);
        std::cout << "Purchase failed: could not save updated data to disk.\n";
        return false;
    }

    std::cout << std::fixed << std::setprecision(2)
              << "Purchase successful! Order ID: " << newOrderID
              << " | Total: " << newOrder.getTotal() << " EGP\n";
    return true;
}

bool StoreSystem::returnProduct(const std::string& orderID, int quantity) {
    if (currentCustomerID.empty()) {
        std::cout << "Return failed: please sign in as a customer first.\n";
        return false;
    }

    if (quantity <= 0) {
        std::cout << "Return failed: return quantity must be greater than zero.\n";
        return false;
    }

    Orders* order = orders.searchOrders(orderID);
    if (order == nullptr) {
        std::cout << "Return failed: order ID '" << orderID << "' was not found.\n";
        return false;
    }

    if (order->getCustomerID() != currentCustomerID) {
        std::cout << "Return failed: order '" << orderID << "' does not belong to your account.\n";
        return false;
    }

    const int remainingReturnable = order->getRemainingReturnable();
    if (quantity > remainingReturnable) {
        std::cout << "Return failed: you can return at most " << remainingReturnable
                  << " more unit(s) for order '" << orderID << "'.\n";
        return false;
    }

    Product* product = products.searchProduct(order->getProductID());
    if (product == nullptr) {
        std::cout << "Return failed: original product '" << order->getProductID()
                  << "' no longer exists in inventory.\n";
        return false;
    }

    const int previousStock = product->getStockQuantity();
    const int previousReturned = order->getReturnedQuantity();

    if (!order->returnItems(quantity)) {
        std::cout << "Return failed: invalid return quantity.\n";
        return false;
    }
    product->setStockQuantity(previousStock + quantity);

    const bool savedProducts = fileManager.saveProducts(products);
    const bool savedOrders = savedProducts && fileManager.saveOrders(orders);
    if (!savedProducts || !savedOrders) {
        product->setStockQuantity(previousStock);
        order->setReturnedQuantity(previousReturned);
        fileManager.saveProducts(products);
        fileManager.saveOrders(orders);
        std::cout << "Return failed: could not save updated data to disk.\n";
        return false;
    }

    std::cout << std::fixed << std::setprecision(2)
              << "Return successful! Returned " << quantity << " unit(s) of '"
              << order->getProductName() << "' (Refund: " << (quantity * order->getUnitPrice())
              << " EGP).\n";
    return true;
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
