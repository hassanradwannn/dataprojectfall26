#include "ProductList.h"

#include <iomanip>
#include <iostream>

namespace {

void printProductTableHeader() {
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

} // namespace

// Generic storage and lifetime are inherited from LinkedList<Product>.
ProductList::ProductList() = default;
ProductList::~ProductList() = default;
const ProductNode* ProductList::getHead() const { return LinkedList<Product>::getHead(); }
bool ProductList::isEmpty() const { return LinkedList<Product>::isEmpty(); }
int ProductList::size() const { return static_cast<int>(LinkedList<Product>::size()); }
void ProductList::clear() { LinkedList<Product>::clear(); }

bool ProductList::addProduct(const Product& value) {
    if (value.getProductID().empty() || searchProduct(value.getProductID()) != nullptr) {
        return false;
    }
    pushBack(value);
    return true;
}

Product* ProductList::searchProduct(const std::string& id) {
    if (id.empty()) {
        return nullptr;
    }
    return findIf([&](const Product& product) {
        return product.getProductID() == id;
    });
}

const Product* ProductList::searchProduct(const std::string& id) const {
    if (id.empty()) {
        return nullptr;
    }
    return findIf([&](const Product& product) {
        return product.getProductID() == id;
    });
}

bool ProductList::updateProduct(const std::string& id, const Product& replacement) {
    // Reject missing IDs or attempts to mutate the product's primary key.
    if (id.empty() || replacement.getProductID() != id) {
        return false;
    }
    return updateIf([&](const Product& product) {
        return product.getProductID() == id;
    }, replacement);
}

bool ProductList::deleteProduct(const std::string& id) {
    if (id.empty()) {
        return false;
    }
    return removeIf([&](const Product& product) {
        return product.getProductID() == id;
    });
}

void ProductList::displayAllProducts() const {
    if (isEmpty()) {
        std::cout << "No products found in inventory.\n";
        return;
    }

    printProductTableHeader();
    forEach([](const Product& product) {
        product.display();
    });
}

void ProductList::displayAvailableProducts() const {
    int shownCount = 0;

    forEach([&](const Product& product) {
        if (product.getStockQuantity() > 0) {
            if (shownCount == 0) {
                printProductTableHeader();
            }
            product.display();
            ++shownCount;
        }
    });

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
    forEach([&](const Product& product) {
        if (product.getStockQuantity() < threshold) {
            if (shownCount == 0) {
                printProductTableHeader();
            }
            product.display();
            ++shownCount;
        }
    });

    if (shownCount == 0) {
        std::cout << "No products have stock below " << threshold << ".\n";
    }
}
