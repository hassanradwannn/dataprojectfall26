#include "FileManager.h"
#include "DateValidator.h"
#include "TextIO.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

static bool ensureParentDirectory(const std::filesystem::path& filePath) {
    const std::filesystem::path parent = filePath.parent_path();
    if (parent.empty()) {
        return true;
    }

    std::error_code ec;
    if (std::filesystem::exists(parent, ec)) {
        return !ec && std::filesystem::is_directory(parent, ec) && !ec;
    }
    if (ec) {
        return false;
    }

    std::filesystem::create_directories(parent, ec);
    return !ec;
}

static bool openInputOrCreate(std::ifstream& input, const char* path, const char* label) {
    input.open(path);
    if (input.is_open()) {
        return true;
    }

    std::error_code ec;
    const std::filesystem::path filePath(path);
    const bool exists = std::filesystem::exists(filePath, ec);
    if (ec || exists) {
        std::cerr << "Error: could not open " << label << " file: " << path << '\n';
        return false;
    }

    if (!ensureParentDirectory(filePath)) {
        std::cerr << "Error: could not create directory for " << label << " file: " << path << '\n';
        return false;
    }

    std::ofstream output(filePath, std::ios::out);
    if (!output.is_open() || !output.good()) {
        std::cerr << "Error: could not create " << label << " file: " << path << '\n';
        return false;
    }
    return true;
}

static bool openOutput(std::ofstream& output, const char* path, const char* label) {
    if (!ensureParentDirectory(path)) {
        std::cerr << "Error: could not create directory for " << label << " file: " << path << '\n';
        return false;
    }

    output.open(path, std::ios::trunc);
    if (!output.is_open()) {
        std::cerr << "Error: could not open " << label << " file for writing: " << path << '\n';
        return false;
    }
    return true;
}

static bool finishOutput(std::ofstream& output, const char* path, const char* label) {
    output.flush();
    if (!output.good()) {
        std::cerr << "Error: failed while writing " << label << " file: " << path << '\n';
        return false;
    }
    return true;
}

bool FileManager::loadProducts(ProductList& records, const char* path) const {
    records.clear();
    if (path == nullptr) {
        return false;
    }

    std::ifstream input;
    if (!openInputOrCreate(input, path, "products")) {
        return false;
    }
    if (!input.is_open()) {
        return true;
    }

    std::string line;
    int lineNum = 0;
    while (TextIO::readLine(input, line)) {
        ++lineNum;
        if (line.empty()) {
            continue;
        }

        std::string fields[6];
        double price = 0.0;
        int stock = 0;

        if (!TextIO::splitFields(line, '|', fields, 6) ||
            !TextIO::isRecordText(fields[0]) ||
            !TextIO::isRecordText(fields[1]) ||
            !TextIO::isRecordText(fields[2]) ||
            !TextIO::parseDouble(fields[3], price) || price <= 0.0 ||
            !TextIO::parseInt(fields[4], stock) || stock < 0 ||
            !DateValidator::isValidDate(fields[5])) {
            std::cerr << "Error: malformed product record at line " << lineNum << " in " << path << '\n';
            records.clear();
            return false;
        }

        Product item(fields[0], fields[1], fields[2], price, stock, fields[5]);
        if (!records.addProduct(item)) {
            std::cerr << "Error: duplicate product ID '" << fields[0] << "' at line " << lineNum << " in " << path << '\n';
            records.clear();
            return false;
        }
    }

    return !input.bad();
}

bool FileManager::saveProducts(const ProductList& records, const char* path) const {
    if (path == nullptr) {
        return false;
    }

    std::ofstream output;
    if (!openOutput(output, path, "products")) {
        return false;
    }

    output << std::fixed << std::setprecision(2);
    for (const LinkedListNode<Product>* cur = records.getHead(); cur != nullptr; cur = cur->next) {
        const Product& p = cur->data;
        output << p.getProductID() << '|'
               << p.getName() << '|'
               << p.getBrand() << '|'
               << p.getPrice() << '|'
               << p.getStockQuantity() << '|'
               << p.getExpiryDate() << '\n';
    }

    return finishOutput(output, path, "products");
}

bool FileManager::loadCustomers(CustomerList& records, const char* path) const {
    records.clear();
    if (path == nullptr) {
        return false;
    }

    std::ifstream input;
    if (!openInputOrCreate(input, path, "customers")) {
        return false;
    }
    if (!input.is_open()) {
        return true;
    }

    std::string line;
    int lineNum = 0;
    while (TextIO::readLine(input, line)) {
        ++lineNum;
        if (line.empty()) {
            continue;
        }

        std::string fields[4];
        if (!TextIO::splitFields(line, '|', fields, 4) ||
            !TextIO::isRecordText(fields[0]) ||
            !TextIO::isRecordText(fields[1]) ||
            !TextIO::isRecordText(fields[2]) ||
            !TextIO::isRecordText(fields[3])) {
            std::cerr << "Error: malformed customer record at line " << lineNum << " in " << path << '\n';
            records.clear();
            return false;
        }

        if (records.searchByUsername(fields[2]) != nullptr) {
            std::cerr << "Error: duplicate customer username '" << fields[2] << "' at line " << lineNum << " in " << path << '\n';
            records.clear();
            return false;
        }

        Customer item(fields[0], fields[1], fields[2], fields[3]);
        if (!records.addCustomer(item)) {
            std::cerr << "Error: duplicate customer ID '" << fields[0] << "' at line " << lineNum << " in " << path << '\n';
            records.clear();
            return false;
        }
    }

    return !input.bad();
}

bool FileManager::saveCustomers(const CustomerList& records, const char* path) const {
    if (path == nullptr) {
        return false;
    }

    std::ofstream output;
    if (!openOutput(output, path, "customers")) {
        return false;
    }

    for (const LinkedListNode<Customer>* cur = records.getHead(); cur != nullptr; cur = cur->next) {
        const Customer& c = cur->data;
        output << c.getCustomerID() << '|'
               << c.getName() << '|'
               << c.getUsername() << '|'
               << c.getPassword() << '\n';
    }

    return finishOutput(output, path, "customers");
}

bool FileManager::loadOrders(OrdersList& records, const char* path) const {
    records.clear();
    if (path == nullptr) {
        return false;
    }

    std::ifstream input;
    if (!openInputOrCreate(input, path, "orders")) {
        return false;
    }
    if (!input.is_open()) {
        return true;
    }

    std::string line;
    int lineNum = 0;
    while (TextIO::readLine(input, line)) {
        ++lineNum;
        if (line.empty()) {
            continue;
        }

        std::string fields[9];
        int qty = 0;
        double unitPrice = 0.0;
        int returnedQty = 0;

        if (!TextIO::splitFields(line, '|', fields, 9) ||
            !TextIO::isRecordText(fields[0]) ||
            !TextIO::isRecordText(fields[1]) ||
            !TextIO::isRecordText(fields[2]) ||
            !TextIO::isRecordText(fields[3]) ||
            !TextIO::isRecordText(fields[4]) ||
            !TextIO::parseInt(fields[5], qty) || qty <= 0 ||
            !TextIO::parseDouble(fields[6], unitPrice) || unitPrice <= 0.0 ||
            !DateValidator::isValidDate(fields[7]) ||
            !TextIO::parseInt(fields[8], returnedQty) ||
            returnedQty < 0 || returnedQty > qty) {
            std::cerr << "Error: malformed order record at line " << lineNum << " in " << path << '\n';
            records.clear();
            return false;
        }

        Orders item(fields[0], fields[1], fields[2], fields[3], fields[4],
                    qty, unitPrice, fields[7], returnedQty);
        if (!records.addOrders(item)) {
            std::cerr << "Error: duplicate order ID '" << fields[0] << "' at line " << lineNum << " in " << path << '\n';
            records.clear();
            return false;
        }
    }

    return !input.bad();
}

bool FileManager::saveOrders(const OrdersList& records, const char* path) const {
    if (path == nullptr) {
        return false;
    }

    std::ofstream output;
    if (!openOutput(output, path, "orders")) {
        return false;
    }

    output << std::fixed << std::setprecision(2);
    for (const LinkedListNode<Orders>* cur = records.getHead(); cur != nullptr; cur = cur->next) {
        const Orders& o = cur->data;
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

    return finishOutput(output, path, "orders");
}

bool FileManager::loadAdmins(AdminList& records, const char* path) const {
    records.clear();
    if (path == nullptr) {
        return false;
    }

    std::ifstream input;
    if (!openInputOrCreate(input, path, "admins")) {
        return false;
    }
    if (!input.is_open()) {
        return true;
    }

    std::string line;
    int lineNum = 0;
    while (TextIO::readLine(input, line)) {
        ++lineNum;
        if (line.empty()) {
            continue;
        }

        std::string fields[3];
        if (!TextIO::splitFields(line, '|', fields, 3) ||
            !TextIO::isRecordText(fields[0]) ||
            !TextIO::isRecordText(fields[1]) ||
            !TextIO::isRecordText(fields[2])) {
            std::cerr << "Error: malformed admin record at line " << lineNum << " in " << path << '\n';
            records.clear();
            return false;
        }

        if (records.searchByUsername(fields[1]) != nullptr) {
            std::cerr << "Error: duplicate admin username '" << fields[1] << "' at line " << lineNum << " in " << path << '\n';
            records.clear();
            return false;
        }

        Admin item(fields[0], fields[1], fields[2]);
        if (!records.addAdmin(item)) {
            std::cerr << "Error: duplicate admin ID '" << fields[0] << "' at line " << lineNum << " in " << path << '\n';
            records.clear();
            return false;
        }
    }

    return !input.bad();
}

bool FileManager::saveAdmins(const AdminList& records, const char* path) const {
    if (path == nullptr) {
        return false;
    }

    std::ofstream output;
    if (!openOutput(output, path, "admins")) {
        return false;
    }

    for (const LinkedListNode<Admin>* cur = records.getHead(); cur != nullptr; cur = cur->next) {
        const Admin& a = cur->data;
        output << a.getAdminID() << '|'
               << a.getUsername() << '|'
               << a.getPassword() << '\n';
    }

    return finishOutput(output, path, "admins");
}

bool FileManager::loadAll(ProductList& products,
                          CustomerList& customers,
                          OrdersList& orders,
                          AdminList& admins) const {
    const bool loadedProducts = loadProducts(products);
    const bool loadedCustomers = loadCustomers(customers);
    const bool loadedOrders = loadOrders(orders);
    const bool loadedAdmins = loadAdmins(admins);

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
    const bool savedProducts = saveProducts(products);
    const bool savedCustomers = saveCustomers(customers);
    const bool savedOrders = saveOrders(orders);
    const bool savedAdmins = saveAdmins(admins);
    return savedProducts && savedCustomers && savedOrders && savedAdmins;
}
