#include "FileManager.h"

bool FileManager::loadProducts(ProductList&, const char*) const {
    // TODO(member 5): open, parse and validate products.txt; handle errors.
    return false;
}
bool FileManager::saveProducts(const ProductList&, const char*) const {
    // TODO(member 5): write products.txt in the agreed format; check stream state.
    return false;
}

bool FileManager::loadCustomers(CustomerList&, const char*) const {
    // TODO(member 5): open, parse and validate customers.txt; handle errors.
    return false;
}
bool FileManager::saveCustomers(const CustomerList&, const char*) const {
    // TODO(member 5): write customers.txt in the agreed format; check stream state.
    return false;
}

bool FileManager::loadOrders(OrdersList&, const char*) const {
    // TODO(member 5): open, parse and validate orders.txt; handle errors.
    return false;
}
bool FileManager::saveOrders(const OrdersList&, const char*) const {
    // TODO(member 5): write orders.txt in the agreed format; check stream state.
    return false;
}

bool FileManager::loadAdmins(AdminList&, const char*) const {
    // TODO(member 5): open, parse and validate admins.txt; handle errors.
    return false;
}
bool FileManager::saveAdmins(const AdminList&, const char*) const {
    // TODO(member 5): write admins.txt in the agreed format; check stream state.
    return false;
}

bool FileManager::loadAll(ProductList&, CustomerList&, OrdersList&, AdminList&) const {
    // TODO(member 5): orchestrate all four loads; never overwrite data after a failed load.
    return false;
}
bool FileManager::saveAll(const ProductList&, const CustomerList&, const OrdersList&, const AdminList&) const {
    // TODO(member 5): orchestrate all four saves; report any errors.
    return false;
}
