#ifndef PRODUCTLIST_H
#define PRODUCTLIST_H

#include "ProductNode.h"

class ProductList : protected LinkedList<Product> {
public:
    ProductList();
    ~ProductList();
    ProductList(const ProductList&) = delete;
    ProductList& operator=(const ProductList&) = delete;

    const ProductNode* getHead() const;
    bool isEmpty() const;
    int size() const;
    void clear();

    bool addProduct(const Product& value);
    Product* searchProduct(const std::string& id);
    const Product* searchProduct(const std::string& id) const;
    bool updateProduct(const std::string& id, const Product& replacement);
    bool deleteProduct(const std::string& id);
    void displayAllProducts() const;
    void displayAvailableProducts() const;
    void displayLowStock(int threshold) const;
};

#endif
