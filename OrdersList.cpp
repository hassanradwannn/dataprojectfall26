#include "OrdersList.h"

#include <iomanip>
#include <iostream>

const LinkedListNode<Orders>* OrdersList::getHead() const { return LinkedList<Orders>::getHead(); }
bool OrdersList::isEmpty() const { return LinkedList<Orders>::isEmpty(); }
int OrdersList::size() const { return static_cast<int>(LinkedList<Orders>::size()); }
void OrdersList::clear() { LinkedList<Orders>::clear(); }

bool OrdersList::addOrders(const Orders& item) {
    if (item.getOrderID().empty() || searchOrders(item.getOrderID()) != nullptr) {
        return false;
    }
    pushBack(item);
    return true;
}

Orders* OrdersList::searchOrders(const std::string& id) {
    if (id.empty()) {
        return nullptr;
    }
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getOrderID() == id) {
            return &cur->data;
        }
    }
    return nullptr;
}

bool OrdersList::updateOrders(const std::string& id, const Orders& updated) {
    if (id.empty() || updated.getOrderID() != id) {
        return false;
    }
    Orders* item = searchOrders(id);
    if (item == nullptr) {
        return false;
    }
    *item = updated;
    return true;
}

bool OrdersList::deleteOrders(const std::string& id) {
    if (id.empty()) {
        return false;
    }
    Node* prev = nullptr;
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.getOrderID() == id) {
            unlink(prev, cur);
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

int OrdersList::countOrdersForCustomer(const std::string& customerID) const {
    if (customerID.empty()) {
        return 0;
    }
    int total = 0;
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getCustomerID() == customerID) {
            ++total;
        }
    }
    return total;
}

void OrdersList::displayReceiptsForCustomer(const std::string& customerID) const {
    int total = 0;
    double grandOriginal = 0.0;
    double grandRefunded = 0.0;

    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        const Orders& order = cur->data;
        if (order.getCustomerID() == customerID) {
            order.displayReceipt();
            grandOriginal += order.getTotal();
            grandRefunded += order.getReturnedQuantity() * order.getUnitPrice();
            ++total;
        }
    }

    if (total == 0) {
        std::cout << "No receipts found for customer " << customerID << ".\n";
        return;
    }

    std::cout << std::fixed << std::setprecision(2)
              << "================ RECEIPT SUMMARY ================\n"
              << "  Total Orders   : " << total << '\n'
              << "  Original Total : " << grandOriginal << " EGP\n"
              << "  Total Refunded : " << grandRefunded << " EGP\n"
              << "  Net Payable    : " << (grandOriginal - grandRefunded) << " EGP\n"
              << "=================================================\n";
}

void OrdersList::displayHistoryForCustomer(const std::string& customerID) const {
    int total = 0;

    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        const Orders& order = cur->data;
        if (order.getCustomerID() == customerID) {
            if (total == 0) {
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
            ++total;
        }
    }

    if (total == 0) {
        std::cout << "No order history found for customer " << customerID << ".\n";
    }
}

bool OrdersList::hasOutstandingReturns(const std::string& productID) const {
    if (productID.empty()) {
        return false;
    }
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getProductID() == productID && cur->data.getRemainingReturnable() > 0) {
            return true;
        }
    }
    return false;
}

bool OrdersList::referencesProduct(const std::string& productID) const {
    if (productID.empty()) {
        return false;
    }
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getProductID() == productID) {
            return true;
        }
    }
    return false;
}
