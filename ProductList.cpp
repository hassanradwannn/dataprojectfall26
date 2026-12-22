#include "ProductList.h"

#include <iomanip>
#include <iostream>

static void printProductTableHeader() {
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(24) << "Product Name"
              << std::setw(18) << "Brand"
              << std::right << std::setw(12) << "Price"
              << std::setw(7)  << "Stock"
              << "   " << std::left << std::setw(12) << "Expiry"
              << "Status\n";
    std::cout << std::string(94, '-') << '\n';
}

const LinkedListNode<Product>* ProductList::getHead() const { return LinkedList<Product>::getHead(); }
bool ProductList::isEmpty() const { return LinkedList<Product>::isEmpty(); }
int ProductList::size() const { return static_cast<int>(LinkedList<Product>::size()); }
void ProductList::clear() { LinkedList<Product>::clear(); }

bool ProductList::addProduct(const Product& item) {
    if (item.getProductID().empty() || searchProduct(item.getProductID()) != nullptr) {
        return false;
    }
    pushBack(item);
    return true;
}

Product* ProductList::searchProduct(const std::string& id) {
    if (id.empty()) {
        return nullptr;
    }
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getProductID() == id) {
            return &cur->data;
        }
    }
    return nullptr;
}

const Product* ProductList::searchProduct(const std::string& id) const {
    if (id.empty()) {
        return nullptr;
    }
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getProductID() == id) {
            return &cur->data;
        }
    }
    return nullptr;
}

bool ProductList::updateProduct(const std::string& id, const Product& updated) {
    if (id.empty() || updated.getProductID() != id) {
        return false;
    }
    Product* item = searchProduct(id);
    if (item == nullptr) {
        return false;
    }
    *item = updated;
    return true;
}

bool ProductList::deleteProduct(const std::string& id) {
    if (id.empty()) {
        return false;
    }
    Node* prev = nullptr;
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data.getProductID() == id) {
            unlink(prev, cur);
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

void ProductList::displayAllProducts() const {
    if (isEmpty()) {
        std::cout << "No products found in inventory.\n";
        return;
    }

    printProductTableHeader();
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        cur->data.display();
    }
}

void ProductList::displayAvailableProducts() const {
    int shownCount = 0;

    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getStockQuantity() > 0) {
            if (shownCount == 0) {
                printProductTableHeader();
            }
            cur->data.display();
            ++shownCount;
        }
    }

    if (shownCount == 0) {
        std::cout << "No products are currently in stock.\n";
    }
}

void ProductList::displayLowStock(int threshold) const {
    if (threshold < 0) {
        std::cout << "Error: low-stock threshold cannot be negative.\n";
        return;
    }

    int shownCount = 0;
    for (const Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data.getStockQuantity() < threshold) {
            if (shownCount == 0) {
                printProductTableHeader();
            }
            cur->data.display();
            ++shownCount;
        }
    }

    if (shownCount == 0) {
        std::cout << "No products have stock below " << threshold << ".\n";
    }
}
