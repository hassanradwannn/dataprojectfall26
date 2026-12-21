#include "OrdersList.h"

#include <iomanip>
#include <iostream>

// Generic storage and lifetime are inherited from LinkedList<Orders>.
OrdersList::OrdersList() = default;
OrdersList::~OrdersList() = default;
const OrdersNode* OrdersList::getHead() const { return LinkedList<Orders>::getHead(); }
bool OrdersList::isEmpty() const { return LinkedList<Orders>::isEmpty(); }
int OrdersList::size() const { return static_cast<int>(LinkedList<Orders>::size()); }
void OrdersList::clear() { LinkedList<Orders>::clear(); }

bool OrdersList::addOrders(const Orders& value) {
    if (value.getOrderID().empty() || searchOrders(value.getOrderID()) != nullptr) {
        return false;
    }
    pushBack(value);
    return true;
}

Orders* OrdersList::searchOrders(const std::string& id) {
    if (id.empty()) {
        return nullptr;
    }
    return findIf([&](const Orders& order) {
        return order.getOrderID() == id;
    });
}

const Orders* OrdersList::searchOrders(const std::string& id) const {
    if (id.empty()) {
        return nullptr;
    }
    return findIf([&](const Orders& order) {
        return order.getOrderID() == id;
    });
}

bool OrdersList::updateOrders(const std::string& id, const Orders& replacement) {
    if (id.empty() || replacement.getOrderID() != id) {
        return false;
    }
    return updateIf([&](const Orders& order) {
        return order.getOrderID() == id;
    }, replacement);
}

bool OrdersList::deleteOrders(const std::string& id) {
    if (id.empty()) {
        return false;
    }
    return removeIf([&](const Orders& order) {
        return order.getOrderID() == id;
    });
}

int OrdersList::countOrdersForCustomer(const std::string& customerID) const {
    if (customerID.empty()) {
        return 0;
    }
    return static_cast<int>(countIf([&](const Orders& order) {
        return order.getCustomerID() == customerID;
    }));
}

void OrdersList::displayReceiptsForCustomer(const std::string& customerID) const {
    int count = 0;
    double grandOriginal = 0.0;
    double grandRefunded = 0.0;

    forEach([&](const Orders& order) {
        if (order.getCustomerID() == customerID) {
            order.displayReceipt();
            grandOriginal += order.getTotal();
            grandRefunded += order.getReturnedQuantity() * order.getUnitPrice();
            ++count;
        }
    });

    if (count == 0) {
        std::cout << "No receipts found for customer " << customerID << ".\n";
        return;
    }

    std::cout << std::fixed << std::setprecision(2)
              << "================ RECEIPT SUMMARY ================\n"
              << "  Total Orders   : " << count << '\n'
              << "  Original Total : " << grandOriginal << " EGP\n"
              << "  Total Refunded : " << grandRefunded << " EGP\n"
              << "  Net Payable    : " << (grandOriginal - grandRefunded) << " EGP\n"
              << "=================================================\n";
}

void OrdersList::displayHistoryForCustomer(const std::string& customerID) const {
    int count = 0;

    forEach([&](const Orders& order) {
        if (order.getCustomerID() == customerID) {
            if (count == 0) {
                std::cout << std::left
                          << std::setw(8)  << "OrderID"
                          << std::setw(12) << "Date"
                          << std::setw(8)  << "ProdID"
                          << std::setw(22) << "Product Name"
                          << std::right
                          << std::setw(5)  << "Qty"
                          << std::setw(6)  << "Ret"
                          << std::setw(11) << "Net Total"
                          << "   " << std::left << "Status\n";
                std::cout << std::string(90, '-') << '\n';
            }

            std::string status = "Completed";
            if (order.getReturnedQuantity() >= order.getQuantity()) {
                status = "Fully Returned";
            } else if (order.getReturnedQuantity() > 0) {
                status = "Partially Returned";
            }

            const double netTotal = order.getRemainingReturnable() * order.getUnitPrice();
            std::cout << std::left
                      << std::setw(8)  << order.getOrderID()
                      << std::setw(12) << order.getOrderDate()
                      << std::setw(8)  << order.getProductID()
                      << std::setw(22) << order.getProductName()
                      << std::right
                      << std::setw(5)  << order.getQuantity()
                      << std::setw(6)  << order.getReturnedQuantity()
                      << std::setw(10) << std::fixed << std::setprecision(2) << netTotal << " EGP"
                      << "   " << std::left << status << '\n';
            ++count;
        }
    });

    if (count == 0) {
        std::cout << "No order history found for customer " << customerID << ".\n";
    }
}

bool OrdersList::hasOutstandingReturns(const std::string& productID) const {
    if (productID.empty()) {
        return false;
    }
    return findIf([&](const Orders& order) {
        return order.getProductID() == productID && order.getRemainingReturnable() > 0;
    }) != nullptr;
}

bool OrdersList::referencesProduct(const std::string& productID) const {
    if (productID.empty()) {
        return false;
    }
    return findIf([&](const Orders& order) {
        return order.getProductID() == productID;
    }) != nullptr;
}
