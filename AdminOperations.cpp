#include "StoreSystem.h"
#include "DateValidator.h"
#include "TextIO.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

bool StoreSystem::loginAdmin(const std::string& username, const std::string& password) {
    if (username.empty() || password.empty()) {
        std::cout << "Admin sign-in failed: username and password are required.\n";
        return false;
    }

    Admin* admin = admins.searchByUsername(username);
    if (admin == nullptr || !admin->checkCredentials(username, password)) {
        std::cout << "Admin sign-in failed: invalid credentials.\n";
        return false;
    }

    currentCustomerID.clear();
    currentAdminID = admin->getAdminID();
    std::cout << "Admin signed in: " << admin->getUsername()
              << " (" << currentAdminID << ").\n";
    return true;
}

std::string StoreSystem::generateProductID() const {
    // Group 07 product IDs start at P0701.
    int maxSuffix = 700;

    auto scanID = [&](const std::string& id) {
        if (id.size() > 1 && id[0] == 'P') {
            int suffix = 0;
            if (TextIO::parseInt(id.substr(1), suffix) && suffix > maxSuffix) {
                maxSuffix = suffix;
            }
        }
    };

    for (const ProductNode* current = products.getHead(); current != nullptr; current = current->next) {
        scanID(current->data.getProductID());
    }
    // Also scan historical orders so deleted product IDs are never reused.
    for (const OrdersNode* current = orders.getHead(); current != nullptr; current = current->next) {
        scanID(current->data.getProductID());
    }

    int nextSuffix = maxSuffix + 1;
    while (true) {
        std::ostringstream out;
        out << 'P' << std::setfill('0') << std::setw(4) << nextSuffix;
        const std::string candidate = out.str();
        if (products.searchProduct(candidate) == nullptr && !orders.referencesProduct(candidate)) {
            return candidate;
        }
        ++nextSuffix;
    }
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
        std::cout << "Access denied: administrator sign-in required.\n";
        return false;
    }

    if (!TextIO::isRecordText(name) || !TextIO::isRecordText(brand)) {
        std::cout << "Add product failed: name and brand must be non-empty and cannot contain '|'.\n";
        return false;
    }
    if (price <= 0.0) {
        std::cout << "Add product failed: price must be greater than zero.\n";
        return false;
    }
    if (stockQuantity < 0) {
        std::cout << "Add product failed: stock quantity cannot be negative.\n";
        return false;
    }
    if (!DateValidator::isValidDate(expiryDate)) {
        std::cout << "Add product failed: expiry date must be a valid YYYY-MM-DD date.\n";
        return false;
    }

    const std::string newID = generateProductID();
    Product newProduct(newID, name, brand, price, stockQuantity, expiryDate);
    if (!products.addProduct(newProduct)) {
        std::cout << "Add product failed: could not insert product into inventory.\n";
        return false;
    }

    if (!fileManager.saveProducts(products)) {
        products.deleteProduct(newID);
        std::cout << "Add product failed: could not save products to disk.\n";
        return false;
    }

    std::cout << "Product added successfully! Assigned Product ID: " << newID << '\n';
    return true;
}

bool StoreSystem::adjustProduct(const std::string& productID, const Product& replacement) {
    if (currentAdminID.empty()) {
        std::cout << "Access denied: administrator sign-in required.\n";
        return false;
    }

    Product* existing = products.searchProduct(productID);
    if (existing == nullptr) {
        std::cout << "Adjust failed: product ID '" << productID << "' was not found.\n";
        return false;
    }

    if (replacement.getProductID() != productID) {
        std::cout << "Adjust failed: product ID cannot be changed.\n";
        return false;
    }
    if (!TextIO::isRecordText(replacement.getName()) || !TextIO::isRecordText(replacement.getBrand())) {
        std::cout << "Adjust failed: name and brand must be non-empty and cannot contain '|'.\n";
        return false;
    }
    if (replacement.getPrice() <= 0.0) {
        std::cout << "Adjust failed: price must be greater than zero.\n";
        return false;
    }
    if (replacement.getStockQuantity() < 0) {
        std::cout << "Adjust failed: stock quantity cannot be negative.\n";
        return false;
    }
    if (!DateValidator::isValidDate(replacement.getExpiryDate())) {
        std::cout << "Adjust failed: expiry date must be a valid YYYY-MM-DD date.\n";
        return false;
    }

    const Product backup = *existing;
    if (!products.updateProduct(productID, replacement)) {
        std::cout << "Adjust failed: could not update product.\n";
        return false;
    }

    if (!fileManager.saveProducts(products)) {
        products.updateProduct(productID, backup);
        std::cout << "Adjust failed: could not save products to disk.\n";
        return false;
    }

    std::cout << "Product '" << productID << "' updated successfully.\n";
    return true;
}

bool StoreSystem::deleteProduct(const std::string& productID) {
    if (currentAdminID.empty()) {
        std::cout << "Access denied: administrator sign-in required.\n";
        return false;
    }

    Product* existing = products.searchProduct(productID);
    if (existing == nullptr) {
        std::cout << "Delete failed: product ID '" << productID << "' was not found.\n";
        return false;
    }

    // Protect customers' ability to return previously purchased units.
    if (orders.hasOutstandingReturns(productID)) {
        std::cout << "Delete blocked: product '" << productID
                  << "' still has orders with remaining returnable units.\n";
        return false;
    }

    const Product backup = *existing;
    if (!products.deleteProduct(productID)) {
        std::cout << "Delete failed: could not remove product.\n";
        return false;
    }

    if (!fileManager.saveProducts(products)) {
        products.addProduct(backup);
        std::cout << "Delete failed: could not save products to disk.\n";
        return false;
    }

    std::cout << "Product '" << productID << "' deleted successfully.\n";
    return true;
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

                const Product* existing = products.searchProduct(productID);
                if (existing == nullptr) {
                    std::cout << "Product ID '" << productID << "' was not found.\n";
                    break;
                }

                std::cout << "Press Enter to keep the current value shown in brackets.\n";
                std::string name, brand, priceText, stockText, expiryDate;

                std::cout << "New Name [" << existing->getName() << "]: ";
                if (!TextIO::readLine(std::cin, name)) { logout(); return; }
                if (name.empty()) name = existing->getName();

                std::cout << "New Brand [" << existing->getBrand() << "]: ";
                if (!TextIO::readLine(std::cin, brand)) { logout(); return; }
                if (brand.empty()) brand = existing->getBrand();

                double price = existing->getPrice();
                std::cout << std::fixed << std::setprecision(2)
                          << "New Price [" << price << "]: ";
                if (!TextIO::readLine(std::cin, priceText)) { logout(); return; }
                if (!priceText.empty() && !TextIO::parseDouble(priceText, price)) {
                    std::cout << "Invalid price format.\n";
                    break;
                }

                int stock = existing->getStockQuantity();
                std::cout << "New Stock Quantity [" << stock << "]: ";
                if (!TextIO::readLine(std::cin, stockText)) { logout(); return; }
                if (!stockText.empty() && !TextIO::parseInt(stockText, stock)) {
                    std::cout << "Invalid stock quantity format.\n";
                    break;
                }

                std::cout << "New Expiry Date [" << existing->getExpiryDate() << "] (YYYY-MM-DD): ";
                if (!TextIO::readLine(std::cin, expiryDate)) { logout(); return; }
                if (expiryDate.empty()) expiryDate = existing->getExpiryDate();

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
