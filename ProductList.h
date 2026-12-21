#ifndef PRODUCTLIST_H
#define PRODUCTLIST_H

#include "ProductNode.h"

// Member-owned specialization: inherit generic operations; implement domain methods.
class ProductList : protected LinkedList<Product> {
public:
    ProductList();
    ~ProductList();
    ProductList(const ProductList&) = delete;
    ProductList& operator=(const ProductList&) = delete;

    // Read-only traversal for FileManager. Do not mutate nodes via this pointer.
    const ProductNode* getHead() const;
    bool isEmpty() const;
    int size() const;
    void clear();

    // Return false for empty or duplicate IDs. Domain validation belongs to callers.
    bool addProduct(const Product& value);
    Product* searchProduct(const std::string& id);
    const Product* searchProduct(const std::string& id) const;
    // The replacement must retain the existing ID. Search results are borrowed.
    bool updateProduct(const std::string& id, const Product& replacement);
    bool deleteProduct(const std::string& id);
    // Display all products, including zero-stock items.
    void displayAllProducts() const;
    // Display stock > 0; label expired items.
    void displayAvailableProducts() const;
    // Reject negative threshold; show stock below threshold.
    void displayLowStock(int threshold) const;
};

#endif
