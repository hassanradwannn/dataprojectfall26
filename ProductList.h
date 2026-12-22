#ifndef PRODUCTLIST_H
#define PRODUCTLIST_H

#include "Product.h"
#include "LinkedList.h"

class ProductList : protected LinkedList<Product> {
public:
    const LinkedListNode<Product>* getHead() const;
    bool isEmpty() const;
    int size() const;
    void clear();

    bool addProduct(const Product& item);
    Product* searchProduct(const std::string& id);
    const Product* searchProduct(const std::string& id) const;
    bool updateProduct(const std::string& id, const Product& updated);
    bool deleteProduct(const std::string& id);
    void displayAllProducts() const;
    void displayAvailableProducts() const;
    void displayLowStock(int threshold) const;
};

#endif
