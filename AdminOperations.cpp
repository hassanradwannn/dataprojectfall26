#include "StoreSystem.h"
#include "DateValidator.h"
#include "TextIO.h"

#include <iomanip>
#include <iostream>
#include <string>

bool StoreSystem::loginAdmin(const std::string& username, const std::string& password) {
    if (username.empty() || password.empty()) {
        return setResult(false, "Admin sign-in failed: username and password are required.");
    }

    const Admin* admin = admins.searchByUsername(username);
    if (admin == nullptr || !admin->checkCredentials(username, password)) {
        return setResult(false, "Admin sign-in failed: invalid credentials.");
    }

    currentCustomerID.clear();
    currentAdminID = admin->getAdminID();
    return setResult(true, "Admin signed in: " + admin->getUsername() + " (" + currentAdminID + ").");
}

void StoreSystem::showAdminProducts() const {
    if (currentAdminID.empty()) {
        std::cout << "Access denied: administrator sign-in required.\n";
        return;
    }

    std::cout << "\n----------------- ALL PRODUCTS -------------------\n";
    products.displayAllProducts();
}

bool StoreSystem::addProduct(const std::string& name,
                             const std::string& brand,
                             double price,
                             int stockQuantity,
                             const std::string& expiryDate) {
    if (currentAdminID.empty()) {
        return setResult(false, "Access denied: administrator sign-in required.");
    }

    if (!TextIO::isRecordText(name) || !TextIO::isRecordText(brand)) {
        return setResult(false, "Add product failed: name and brand must be non-empty and cannot contain '|'.");
    }
    if (price <= 0.0) {
        return setResult(false, "Add product failed: price must be greater than zero.");
    }
    if (stockQuantity < 0) {
        return setResult(false, "Add product failed: stock quantity cannot be negative.");
    }
    if (!DateValidator::isValidDate(expiryDate)) {
        return setResult(false, "Add product failed: expiry date must be a valid YYYY-MM-DD date.");
    }

    const std::string newID = generateID('P', 701);
    Product item(newID, name, brand, price, stockQuantity, expiryDate);
    if (!products.addProduct(item)) {
        return setResult(false, "Add product failed: could not insert product into inventory.");
    }

    if (!fileManager.saveProducts(products)) {
        return setResult(false, "Add product failed: could not save products to disk.");
    }

    return setResult(true, "Product added successfully! Assigned Product ID: " + newID);
}

bool StoreSystem::adjustProduct(const std::string& productID, const Product& updated) {
    if (currentAdminID.empty()) {
        return setResult(false, "Access denied: administrator sign-in required.");
    }

    if (products.searchProduct(productID) == nullptr) {
        return setResult(false, "Adjust failed: product ID '" + productID + "' was not found.");
    }

    if (updated.getProductID() != productID) {
        return setResult(false, "Adjust failed: product ID cannot be changed.");
    }
    if (!TextIO::isRecordText(updated.getName()) || !TextIO::isRecordText(updated.getBrand())) {
        return setResult(false, "Adjust failed: name and brand must be non-empty and cannot contain '|'.");
    }
    if (updated.getPrice() <= 0.0) {
        return setResult(false, "Adjust failed: price must be greater than zero.");
    }
    if (updated.getStockQuantity() < 0) {
        return setResult(false, "Adjust failed: stock quantity cannot be negative.");
    }
    if (!DateValidator::isValidDate(updated.getExpiryDate())) {
        return setResult(false, "Adjust failed: expiry date must be a valid YYYY-MM-DD date.");
    }

    if (!products.updateProduct(productID, updated)) {
        return setResult(false, "Adjust failed: could not update product.");
    }

    if (!fileManager.saveProducts(products)) {
        return setResult(false, "Adjust failed: could not save products to disk.");
    }

    return setResult(true, "Product '" + productID + "' updated successfully.");
}

bool StoreSystem::deleteProduct(const std::string& productID) {
    if (currentAdminID.empty()) {
        return setResult(false, "Access denied: administrator sign-in required.");
    }

    if (products.searchProduct(productID) == nullptr) {
        return setResult(false, "Delete failed: product ID '" + productID + "' was not found.");
    }

    if (orders.hasOutstandingReturns(productID)) {
        return setResult(false, "Delete blocked: product '" + productID +
                                "' still has orders with remaining returnable units.");
    }

    if (!products.deleteProduct(productID)) {
        return setResult(false, "Delete failed: could not remove product.");
    }

    if (!fileManager.saveProducts(products)) {
        return setResult(false, "Delete failed: could not save products to disk.");
    }

    return setResult(true, "Product '" + productID + "' deleted successfully.");
}

void StoreSystem::showLowStockReport(int threshold) const {
    if (currentAdminID.empty()) {
        std::cout << "Access denied: administrator sign-in required.\n";
        return;
    }

    if (threshold < 0) {
        std::cout << "Invalid threshold: please enter a non-negative whole number.\n";
        return;
    }

    std::cout << "\n----------- LOW-STOCK REPORT (< " << threshold << ") ------------\n";
    products.displayLowStock(threshold);
}

void StoreSystem::showCustomerOrderReport(const std::string& customerID) const {
    if (currentAdminID.empty()) {
        std::cout << "Access denied: administrator sign-in required.\n";
        return;
    }

    const Customer* customer = customers.searchCustomer(customerID);
    if (customer == nullptr) {
        std::cout << "Customer ID '" << customerID << "' was not found.\n";
        return;
    }

    const int orderCount = orders.countOrdersForCustomer(customerID);
    std::cout << "\n------------- CUSTOMER ORDER REPORT --------------\n"
              << "  Customer ID : " << customer->getCustomerID() << '\n'
              << "  Name        : " << customer->getName() << '\n'
              << "  Username    : " << customer->getUsername() << '\n'
              << "  Total Orders: " << orderCount << '\n'
              << "--------------------------------------------------\n";
}

void StoreSystem::adminPortal() {
    while (true) {
        std::cout << "\n================== ADMIN PORTAL ==================\n"
                  << "  1. Admin Sign In\n"
                  << "  2. Back to Main Menu\n"
                  << "==================================================\n"
                  << "Enter your choice: ";

        std::string input;
        if (!TextIO::readLine(std::cin, input)) {
            return;
        }

        int choice = 0;
        if (!TextIO::parseInt(input, choice)) {
            std::cout << "Invalid input. Please enter 1 or 2.\n";
            continue;
        }

        if (choice == 1) {
            std::string username;
            std::string password;
            std::cout << "Admin Username: ";
            if (!TextIO::readLine(std::cin, username)) return;
            std::cout << "Admin Password: ";
            if (!TextIO::readLine(std::cin, password)) return;

            if (loginAdmin(username, password)) {
                adminDashboard();
            }
        } else if (choice == 2) {
            return;
        } else {
            std::cout << "Invalid choice. Please select 1 or 2.\n";
        }
    }
}

void StoreSystem::adminDashboard() {
    while (!currentAdminID.empty()) {
        std::cout << "\n================= ADMIN DASHBOARD ================\n"
                  << "  1. Display All Products\n"
                  << "  2. Add New Product\n"
                  << "  3. Adjust Product\n"
                  << "  4. Delete Product\n"
                  << "  5. Low-Stock Report\n"
                  << "  6. Customer Order Report\n"
                  << "  7. Log Out\n"
                  << "==================================================\n"
                  << "Enter your choice: ";

        std::string input;
        if (!TextIO::readLine(std::cin, input)) {
            logout();
            return;
        }

        int choice = 0;
        if (!TextIO::parseInt(input, choice)) {
            std::cout << "Invalid input. Please enter a number (1-7).\n";
            continue;
        }

        switch (choice) {
            case 1:
                showAdminProducts();
                break;
            case 2: {
                std::string name, brand, priceText, stockText, expiryDate;
                std::cout << "Product Name: ";
                if (!TextIO::readLine(std::cin, name)) { logout(); return; }
                std::cout << "Brand: ";
                if (!TextIO::readLine(std::cin, brand)) { logout(); return; }
                std::cout << "Price: ";
                if (!TextIO::readLine(std::cin, priceText)) { logout(); return; }
                std::cout << "Stock Quantity: ";
                if (!TextIO::readLine(std::cin, stockText)) { logout(); return; }
                std::cout << "Expiry Date (YYYY-MM-DD): ";
                if (!TextIO::readLine(std::cin, expiryDate)) { logout(); return; }

                double price = 0.0;
                int stock = 0;
                if (!TextIO::parseDouble(priceText, price)) {
                    std::cout << "Invalid price format.\n";
                    break;
                }
                if (!TextIO::parseInt(stockText, stock)) {
                    std::cout << "Invalid stock quantity format.\n";
                    break;
                }
                addProduct(name, brand, price, stock, expiryDate);
                break;
            }
            case 3: {
                showAdminProducts();
                std::string productID;
                std::cout << "\nEnter Product ID to adjust: ";
                if (!TextIO::readLine(std::cin, productID)) { logout(); return; }

                const Product* item = products.searchProduct(productID);
                if (item == nullptr) {
                    std::cout << "Product ID '" << productID << "' was not found.\n";
                    break;
                }

                std::cout << "Press Enter to keep the current value shown in brackets.\n";
                std::string name, brand, priceText, stockText, expiryDate;

                std::cout << "New Name [" << item->getName() << "]: ";
                if (!TextIO::readLine(std::cin, name)) { logout(); return; }
                if (name.empty()) name = item->getName();

                std::cout << "New Brand [" << item->getBrand() << "]: ";
                if (!TextIO::readLine(std::cin, brand)) { logout(); return; }
                if (brand.empty()) brand = item->getBrand();

                double price = item->getPrice();
                std::cout << std::fixed << std::setprecision(2)
                          << "New Price [" << price << "]: ";
                if (!TextIO::readLine(std::cin, priceText)) { logout(); return; }
                if (!priceText.empty() && !TextIO::parseDouble(priceText, price)) {
                    std::cout << "Invalid price format.\n";
                    break;
                }

                int stock = item->getStockQuantity();
                std::cout << "New Stock Quantity [" << stock << "]: ";
                if (!TextIO::readLine(std::cin, stockText)) { logout(); return; }
                if (!stockText.empty() && !TextIO::parseInt(stockText, stock)) {
                    std::cout << "Invalid stock quantity format.\n";
                    break;
                }

                std::cout << "New Expiry Date [" << item->getExpiryDate() << "] (YYYY-MM-DD): ";
                if (!TextIO::readLine(std::cin, expiryDate)) { logout(); return; }
                if (expiryDate.empty()) expiryDate = item->getExpiryDate();

                Product updated(productID, name, brand, price, stock, expiryDate);
                adjustProduct(productID, updated);
                break;
            }
            case 4: {
                showAdminProducts();
                std::string productID;
                std::cout << "\nEnter Product ID to delete: ";
                if (!TextIO::readLine(std::cin, productID)) { logout(); return; }
                deleteProduct(productID);
                break;
            }
            case 5: {
                std::string thresholdText;
                std::cout << "Enter low-stock threshold: ";
                if (!TextIO::readLine(std::cin, thresholdText)) { logout(); return; }

                int threshold = 0;
                if (!TextIO::parseInt(thresholdText, threshold)) {
                    std::cout << "Invalid threshold. Please enter a whole number.\n";
                    break;
                }
                showLowStockReport(threshold);
                break;
            }
            case 6: {
                std::string customerID;
                std::cout << "Enter Customer ID (e.g., C0701): ";
                if (!TextIO::readLine(std::cin, customerID)) { logout(); return; }
                showCustomerOrderReport(customerID);
                break;
            }
            case 7:
                logout();
                std::cout << "Admin logged out.\n";
                return;
            default:
                std::cout << "Invalid choice. Please select 1 through 7.\n";
                break;
        }
    }
}
