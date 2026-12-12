#include "ProductList.h"

// Generic storage and lifetime are inherited from LinkedList<Product>.
ProductList::ProductList() = default;
ProductList::~ProductList() = default;
const ProductNode* ProductList::getHead() const { return LinkedList<Product>::getHead(); }
bool ProductList::isEmpty() const { return LinkedList<Product>::isEmpty(); }
int ProductList::size() const { return static_cast<int>(LinkedList<Product>::size()); }
void ProductList::clear() { LinkedList<Product>::clear(); }

// TODOs below are assigned to member 1.
bool ProductList::addProduct(const Product& /*value*/) {
    // TODO: validate ID and insert using inherited list operations.
    return false;
}

Product* ProductList::searchProduct(const std::string& /*id*/) {
    // TODO: search for an entity by ID.
    return nullptr;
}

const Product* ProductList::searchProduct(const std::string& /*id*/) const {
    // TODO: implement const search by ID.
    return nullptr;
}

bool ProductList::updateProduct(const std::string& /*id*/, const Product& /*replacement*/) {
    // TODO: update matching entity without changing its ID.
    return false;
}

bool ProductList::deleteProduct(const std::string& /*id*/) {
    // TODO: remove matching entity.
    return false;
}

void ProductList::displayAllProducts() const {
    // TODO: display all products.
}

void ProductList::displayAvailableProducts() const {
    // TODO: display products with stock > 0.
}

void ProductList::displayLowStock(int /*threshold*/) const {
    // TODO: validate threshold and display low stock products.
}
