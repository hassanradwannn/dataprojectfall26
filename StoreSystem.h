#ifndef STORE_SYSTEM_H
#define STORE_SYSTEM_H

#include "ProductList.h"
#include "CustomerList.h"
#include "OrdersList.h"
#include "AdminList.h"
#include "FileManager.h"

// Shared interface: member 5 owns this header and coordinates changes.
class StoreSystem {
private:
    ProductList products;
    CustomerList customers;
    OrdersList orders;
    AdminList admins;
    FileManager fileManager;

    std::string currentCustomerID;
    std::string currentAdminID;

    // Member 5: top-level menu.
    void mainMenu();
    // Member 2: customer menus; delegate purchases/returns to member 3.
    void customerPortal();
    void customerDashboard();
    std::string generateCustomerID() const;
    // Member 3: order ID generation.
    std::string generateOrderID() const;
    // Member 4: admin menus and product ID generation.
    void adminPortal();
    void adminDashboard();
    std::string generateProductID() const;

public:
    StoreSystem() = default;

    // Member 5: lifecycle. All business operations return false until implemented.
    void run();
    bool loadData();
    bool saveData();
    void logout();

    // Member 2: registration, authentication and product browsing.
    bool registerCustomer(const std::string& name, const std::string& username, const std::string& password);
    bool loginCustomer(const std::string& username, const std::string& password);
    void showCustomerProducts() const;

    // Member 3: customer must be signed in; validate before modifying either list.
    bool buyProduct(const std::string& productID, int quantity);
    bool returnProduct(const std::string& orderID, int quantity);
    void showMyReceipts() const;
    void showMyOrderHistory() const;

    // Member 4: administrator must be signed in.
    bool loginAdmin(const std::string& username, const std::string& password);
    void showAdminProducts() const;
    bool addProduct(const std::string& name, const std::string& brand, double price,
                    int stockQuantity, const std::string& expiryDate);
    bool adjustProduct(const std::string& productID, const Product& replacement);
    bool deleteProduct(const std::string& productID);
    void showLowStockReport(int threshold) const;
    void showCustomerOrderReport(const std::string& customerID) const;

    // Read-only accessors for GUI layers (preserves encapsulation of linked lists).
    const ProductList& getProducts() const { return products; }
    const CustomerList& getCustomers() const { return customers; }
    const OrdersList& getOrders() const { return orders; }
    const std::string& getCurrentCustomerID() const { return currentCustomerID; }
    const std::string& getCurrentAdminID() const { return currentAdminID; }
};

#endif
