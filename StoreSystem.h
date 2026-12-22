#ifndef STORE_SYSTEM_H
#define STORE_SYSTEM_H

#include "ProductList.h"
#include "CustomerList.h"
#include "OrdersList.h"
#include "AdminList.h"
#include "FileManager.h"

class StoreSystem {
private:
    ProductList products;
    CustomerList customers;
    OrdersList orders;
    AdminList admins;
    FileManager fileManager;

    std::string currentCustomerID;
    std::string currentAdminID;
    std::string lastMessage;

    void mainMenu();
    void customerPortal();
    void customerDashboard();
    void adminPortal();
    void adminDashboard();
    std::string generateID(char prefix, int startNum) const;
    bool setResult(bool ok, const std::string& msg);

public:
    StoreSystem() = default;

    void run();
    bool loadData();
    bool saveData();
    void logout();

    bool registerCustomer(const std::string& name, const std::string& username, const std::string& password);
    bool loginCustomer(const std::string& username, const std::string& password);
    void showCustomerProducts() const;

    bool buyProduct(const std::string& productID, int quantity);
    bool returnProduct(const std::string& orderID, int quantity);
    void showMyReceipts() const;
    void showMyOrderHistory() const;

    bool loginAdmin(const std::string& username, const std::string& password);
    void showAdminProducts() const;
    bool addProduct(const std::string& name, const std::string& brand, double price,
                    int stockQuantity, const std::string& expiryDate);
    bool adjustProduct(const std::string& productID, const Product& updated);
    bool deleteProduct(const std::string& productID);
    void showLowStockReport(int threshold) const;
    void showCustomerOrderReport(const std::string& customerID) const;

    const ProductList& getProducts() const { return products; }
    const CustomerList& getCustomers() const { return customers; }
    const OrdersList& getOrders() const { return orders; }
    const std::string& getCurrentCustomerID() const { return currentCustomerID; }
    const std::string& getCurrentAdminID() const { return currentAdminID; }
    const std::string& getLastMessage() const { return lastMessage; }
};

#endif
