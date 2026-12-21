#include "FileManager.h"
#include "DateValidator.h"
#include "TextIO.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

bool FileManager::loadProducts(ProductList& records, const char* path) const {
    records.clear();
    if (path == nullptr) {
        return false;
    }

    std::ifstream input(path);
    if (!input.is_open()) {
        std::cerr << "Error: could not open products file: " << path << '\n';
        return false;
    }

    std::string line;
    int lineNumber = 0;
    while (TextIO::readLine(input, line)) {
        ++lineNumber;
        if (line.empty()) {
            continue;
        }

        std::string fields[6];
        double price = 0.0;
        int stockQuantity = 0;

        if (!TextIO::splitFields(line, '|', fields, 6) ||
            !TextIO::isRecordText(fields[0]) ||
            !TextIO::isRecordText(fields[1]) ||
            !TextIO::isRecordText(fields[2]) ||
            !TextIO::parseDouble(fields[3], price) || price <= 0.0 ||
            !TextIO::parseInt(fields[4], stockQuantity) || stockQuantity < 0 ||
            !DateValidator::isValidDate(fields[5])) {
            std::cerr << "Error: malformed product record at line " << lineNumber
                      << " in " << path << '\n';
            records.clear();
            return false;
        }

        Product product(fields[0], fields[1], fields[2], price, stockQuantity, fields[5]);
        if (!records.addProduct(product)) {
            std::cerr << "Error: duplicate product ID '" << fields[0]
                      << "' at line " << lineNumber << " in " << path << '\n';
            records.clear();
            return false;
        }
    }

    if (input.bad()) {
        std::cerr << "Error: read failure while reading " << path << '\n';
        records.clear();
        return false;
    }
    return true;
}

bool FileManager::saveProducts(const ProductList& records, const char* path) const {
    if (path == nullptr) {
        return false;
    }

    std::ofstream output(path, std::ios::trunc);
    if (!output.is_open()) {
        std::cerr << "Error: could not open products file for writing: " << path << '\n';
        return false;
    }

    output << std::fixed << std::setprecision(2);
    for (const ProductNode* current = records.getHead(); current != nullptr; current = current->next) {
        const Product& p = current->data;
        output << p.getProductID() << '|'
               << p.getName() << '|'
               << p.getBrand() << '|'
               << p.getPrice() << '|'
               << p.getStockQuantity() << '|'
               << p.getExpiryDate() << '\n';
    }

    output.flush();
    if (!output.good()) {
        std::cerr << "Error: failed while writing products file: " << path << '\n';
        return false;
    }
    return true;
}

bool FileManager::loadCustomers(CustomerList& records, const char* path) const {
    records.clear();
    if (path == nullptr) {
        return false;
    }

    std::ifstream input(path);
    if (!input.is_open()) {
        std::cerr << "Error: could not open customers file: " << path << '\n';
        return false;
    }

    std::string line;
    int lineNumber = 0;
    while (TextIO::readLine(input, line)) {
        ++lineNumber;
        if (line.empty()) {
            continue;
        }

        std::string fields[4];
        if (!TextIO::splitFields(line, '|', fields, 4) ||
            !TextIO::isRecordText(fields[0]) ||
            !TextIO::isRecordText(fields[1]) ||
            !TextIO::isRecordText(fields[2]) ||
            !TextIO::isRecordText(fields[3])) {
            std::cerr << "Error: malformed customer record at line " << lineNumber
                      << " in " << path << '\n';
            records.clear();
            return false;
        }

        if (records.searchByUsername(fields[2]) != nullptr) {
            std::cerr << "Error: duplicate customer username '" << fields[2]
                      << "' at line " << lineNumber << " in " << path << '\n';
            records.clear();
            return false;
        }

        Customer customer(fields[0], fields[1], fields[2], fields[3]);
        if (!records.addCustomer(customer)) {
            std::cerr << "Error: duplicate customer ID '" << fields[0]
                      << "' at line " << lineNumber << " in " << path << '\n';
            records.clear();
            return false;
        }
    }

    if (input.bad()) {
        std::cerr << "Error: read failure while reading " << path << '\n';
        records.clear();
        return false;
    }
    return true;
}

bool FileManager::saveCustomers(const CustomerList& records, const char* path) const {
    if (path == nullptr) {
        return false;
    }

    std::ofstream output(path, std::ios::trunc);
    if (!output.is_open()) {
        std::cerr << "Error: could not open customers file for writing: " << path << '\n';
        return false;
    }

    for (const CustomerNode* current = records.getHead(); current != nullptr; current = current->next) {
        const Customer& c = current->data;
        output << c.getCustomerID() << '|'
               << c.getName() << '|'
               << c.getUsername() << '|'
               << c.getPassword() << '\n';
    }

    output.flush();
    if (!output.good()) {
        std::cerr << "Error: failed while writing customers file: " << path << '\n';
        return false;
    }
    return true;
}

bool FileManager::loadOrders(OrdersList& records, const char* path) const {
    records.clear();
    if (path == nullptr) {
        return false;
    }

    std::ifstream input(path);
    if (!input.is_open()) {
        std::cerr << "Error: could not open orders file: " << path << '\n';
        return false;
    }

    std::string line;
    int lineNumber = 0;
    while (TextIO::readLine(input, line)) {
        ++lineNumber;
        if (line.empty()) {
            continue;
        }

        std::string fields[9];
        int quantity = 0;
        double unitPrice = 0.0;
        int returnedQuantity = 0;

        if (!TextIO::splitFields(line, '|', fields, 9) ||
            !TextIO::isRecordText(fields[0]) ||
            !TextIO::isRecordText(fields[1]) ||
            !TextIO::isRecordText(fields[2]) ||
            !TextIO::isRecordText(fields[3]) ||
            !TextIO::isRecordText(fields[4]) ||
            !TextIO::parseInt(fields[5], quantity) || quantity <= 0 ||
            !TextIO::parseDouble(fields[6], unitPrice) || unitPrice <= 0.0 ||
            !DateValidator::isValidDate(fields[7]) ||
            !TextIO::parseInt(fields[8], returnedQuantity) ||
            returnedQuantity < 0 || returnedQuantity > quantity) {
            std::cerr << "Error: malformed order record at line " << lineNumber
                      << " in " << path << '\n';
            records.clear();
            return false;
        }

        Orders order(fields[0], fields[1], fields[2], fields[3], fields[4],
                     quantity, unitPrice, fields[7], returnedQuantity);
        if (!records.addOrders(order)) {
            std::cerr << "Error: duplicate order ID '" << fields[0]
                      << "' at line " << lineNumber << " in " << path << '\n';
            records.clear();
            return false;
        }
    }

    if (input.bad()) {
        std::cerr << "Error: read failure while reading " << path << '\n';
        records.clear();
        return false;
    }
    return true;
}

bool FileManager::saveOrders(const OrdersList& records, const char* path) const {
    if (path == nullptr) {
        return false;
    }

    std::ofstream output(path, std::ios::trunc);
    if (!output.is_open()) {
        std::cerr << "Error: could not open orders file for writing: " << path << '\n';
        return false;
    }

    output << std::fixed << std::setprecision(2);
    for (const OrdersNode* current = records.getHead(); current != nullptr; current = current->next) {
        const Orders& o = current->data;
        output << o.getOrderID() << '|'
               << o.getCustomerID() << '|'
               << o.getProductID() << '|'
               << o.getProductName() << '|'
               << o.getBrand() << '|'
               << o.getQuantity() << '|'
               << o.getUnitPrice() << '|'
               << o.getOrderDate() << '|'
               << o.getReturnedQuantity() << '\n';
    }

    output.flush();
    if (!output.good()) {
        std::cerr << "Error: failed while writing orders file: " << path << '\n';
        return false;
    }
    return true;
}

bool FileManager::loadAdmins(AdminList& records, const char* path) const {
    records.clear();
    if (path == nullptr) {
        return false;
    }

    std::ifstream input(path);
    if (!input.is_open()) {
        std::cerr << "Error: could not open admins file: " << path << '\n';
        return false;
    }

    std::string line;
    int lineNumber = 0;
    while (TextIO::readLine(input, line)) {
        ++lineNumber;
        if (line.empty()) {
            continue;
        }

        std::string fields[3];
        if (!TextIO::splitFields(line, '|', fields, 3) ||
            !TextIO::isRecordText(fields[0]) ||
            !TextIO::isRecordText(fields[1]) ||
            !TextIO::isRecordText(fields[2])) {
            std::cerr << "Error: malformed admin record at line " << lineNumber
                      << " in " << path << '\n';
            records.clear();
            return false;
        }

        if (records.searchByUsername(fields[1]) != nullptr) {
            std::cerr << "Error: duplicate admin username '" << fields[1]
                      << "' at line " << lineNumber << " in " << path << '\n';
            records.clear();
            return false;
        }

        Admin admin(fields[0], fields[1], fields[2]);
        if (!records.addAdmin(admin)) {
            std::cerr << "Error: duplicate admin ID '" << fields[0]
                      << "' at line " << lineNumber << " in " << path << '\n';
            records.clear();
            return false;
        }
    }

    if (input.bad()) {
        std::cerr << "Error: read failure while reading " << path << '\n';
        records.clear();
        return false;
    }
    return true;
}

bool FileManager::saveAdmins(const AdminList& records, const char* path) const {
    if (path == nullptr) {
        return false;
    }

    std::ofstream output(path, std::ios::trunc);
    if (!output.is_open()) {
        std::cerr << "Error: could not open admins file for writing: " << path << '\n';
        return false;
    }

    for (const AdminNode* current = records.getHead(); current != nullptr; current = current->next) {
        const Admin& a = current->data;
        output << a.getAdminID() << '|'
               << a.getUsername() << '|'
               << a.getPassword() << '\n';
    }

    output.flush();
    if (!output.good()) {
        std::cerr << "Error: failed while writing admins file: " << path << '\n';
        return false;
    }
    return true;
}

bool FileManager::loadAll(ProductList& products,
                          CustomerList& customers,
                          OrdersList& orders,
                          AdminList& admins) const {
    const bool loadedProducts  = loadProducts(products);
    const bool loadedCustomers = loadCustomers(customers);
    const bool loadedOrders    = loadOrders(orders);
    const bool loadedAdmins    = loadAdmins(admins);

    if (!loadedProducts || !loadedCustomers || !loadedOrders || !loadedAdmins) {
        products.clear();
        customers.clear();
        orders.clear();
        admins.clear();
        return false;
    }
    return true;
}

bool FileManager::saveAll(const ProductList& products,
                          const CustomerList& customers,
                          const OrdersList& orders,
                          const AdminList& admins) const {
    const bool savedProducts  = saveProducts(products);
    const bool savedCustomers = saveCustomers(customers);
    const bool savedOrders    = saveOrders(orders);
    const bool savedAdmins    = saveAdmins(admins);
    return savedProducts && savedCustomers && savedOrders && savedAdmins;
}
