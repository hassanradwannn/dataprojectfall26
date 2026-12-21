#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "ProductList.h"
#include "CustomerList.h"
#include "OrdersList.h"
#include "AdminList.h"

// Member 5: exactly four persistent text files. Paths relative to project root.
class FileManager {
public:
    bool loadProducts(ProductList& records, const char* path = "data/products.txt") const;
    bool saveProducts(const ProductList& records, const char* path = "data/products.txt") const;

    bool loadCustomers(CustomerList& records, const char* path = "data/customers.txt") const;
    bool saveCustomers(const CustomerList& records, const char* path = "data/customers.txt") const;

    bool loadOrders(OrdersList& records, const char* path = "data/orders.txt") const;
    bool saveOrders(const OrdersList& records, const char* path = "data/orders.txt") const;

    bool loadAdmins(AdminList& records, const char* path = "data/admins.txt") const;
    bool saveAdmins(const AdminList& records, const char* path = "data/admins.txt") const;

    bool loadAll(ProductList& products, CustomerList& customers, OrdersList& orders, AdminList& admins) const;
    bool saveAll(const ProductList& products, const CustomerList& customers, const OrdersList& orders, const AdminList& admins) const;
};

#endif
