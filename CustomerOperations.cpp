#include "StoreSystem.h"
#include "TextIO.h"

#include <iostream>
#include <string>

bool StoreSystem::registerCustomer(const std::string& name,
                                   const std::string& username,
                                   const std::string& password) {
    if (!TextIO::isRecordText(name) ||
        !TextIO::isRecordText(username) ||
        !TextIO::isRecordText(password)) {
        return setResult(false, "Registration failed: name, username, and password must be non-empty and cannot contain '|'.");
    }

    if (customers.searchByUsername(username) != nullptr) {
        return setResult(false, "Registration failed: username '" + username + "' is already taken.");
    }

    const std::string newID = generateID('C', 701);
    Customer item(newID, name, username, password);
    if (!customers.addCustomer(item)) {
        return setResult(false, "Registration failed: could not add customer record.");
    }

    if (!fileManager.saveCustomers(customers)) {
        return setResult(false, "Registration failed: could not save customer data to disk.");
    }

    return setResult(true, "Registration successful! Your Customer ID is: " + newID);
}

bool StoreSystem::loginCustomer(const std::string& username, const std::string& password) {
    if (username.empty() || password.empty()) {
        return setResult(false, "Sign-in failed: username and password are required.");
    }

    const Customer* customer = customers.searchByUsername(username);
    if (customer == nullptr || !customer->checkCredentials(username, password)) {
        return setResult(false, "Sign-in failed: invalid username or password.");
    }

    currentAdminID.clear();
    currentCustomerID = customer->getCustomerID();
    return setResult(true, "Welcome back, " + customer->getName() + " (" + currentCustomerID + ")!");
}

void StoreSystem::showCustomerProducts() const {
    if (currentCustomerID.empty()) {
        std::cout << "Access denied: please sign in as a customer first.\n";
        return;
    }

    std::cout << "\n--------------- AVAILABLE PRODUCTS ---------------\n";
    products.displayAvailableProducts();
}

void StoreSystem::customerPortal() {
    while (true) {
        std::cout << "\n================ CUSTOMER PORTAL =================\n"
                  << "  1. Sign In\n"
                  << "  2. Register New Account\n"
                  << "  3. Back to Main Menu\n"
                  << "==================================================\n"
                  << "Enter your choice: ";

        std::string input;
        if (!TextIO::readLine(std::cin, input)) {
            return;
        }

        int choice = 0;
        if (!TextIO::parseInt(input, choice)) {
            std::cout << "Invalid input. Please enter a number (1-3).\n";
            continue;
        }

        if (choice == 1) {
            std::string username;
            std::string password;
            std::cout << "Username: ";
            if (!TextIO::readLine(std::cin, username)) return;
            std::cout << "Password: ";
            if (!TextIO::readLine(std::cin, password)) return;

            if (loginCustomer(username, password)) {
                customerDashboard();
            }
        } else if (choice == 2) {
            std::string name;
            std::string username;
            std::string password;
            std::cout << "Full Name: ";
            if (!TextIO::readLine(std::cin, name)) return;
            std::cout << "Choose Username: ";
            if (!TextIO::readLine(std::cin, username)) return;
            std::cout << "Choose Password: ";
            if (!TextIO::readLine(std::cin, password)) return;

            registerCustomer(name, username, password);
        } else if (choice == 3) {
            return;
        } else {
            std::cout << "Invalid choice. Please select 1, 2, or 3.\n";
        }
    }
}

void StoreSystem::customerDashboard() {
    while (!currentCustomerID.empty()) {
        std::cout << "\n=============== CUSTOMER DASHBOARD ===============\n"
                  << "  1. Display Available Products\n"
                  << "  2. Buy a Product\n"
                  << "  3. Return a Product\n"
                  << "  4. Display My Receipts\n"
                  << "  5. View My Order History\n"
                  << "  6. Log Out\n"
                  << "==================================================\n"
                  << "Enter your choice: ";

        std::string input;
        if (!TextIO::readLine(std::cin, input)) {
            logout();
            return;
        }

        int choice = 0;
        if (!TextIO::parseInt(input, choice)) {
            std::cout << "Invalid input. Please enter a number (1-6).\n";
            continue;
        }

        switch (choice) {
            case 1:
                showCustomerProducts();
                break;
            case 2: {
                showCustomerProducts();
                std::string productID;
                std::string qtyText;
                std::cout << "\nEnter Product ID to buy: ";
                if (!TextIO::readLine(std::cin, productID)) { logout(); return; }
                std::cout << "Enter Quantity: ";
                if (!TextIO::readLine(std::cin, qtyText)) { logout(); return; }

                int quantity = 0;
                if (!TextIO::parseInt(qtyText, quantity)) {
                    std::cout << "Invalid quantity. Please enter a whole number.\n";
                    break;
                }
                buyProduct(productID, quantity);
                break;
            }
            case 3: {
                showMyOrderHistory();
                std::string orderID;
                std::string qtyText;
                std::cout << "\nEnter Order ID to return from: ";
                if (!TextIO::readLine(std::cin, orderID)) { logout(); return; }
                std::cout << "Enter Quantity to Return: ";
                if (!TextIO::readLine(std::cin, qtyText)) { logout(); return; }

                int quantity = 0;
                if (!TextIO::parseInt(qtyText, quantity)) {
                    std::cout << "Invalid quantity. Please enter a whole number.\n";
                    break;
                }
                returnProduct(orderID, quantity);
                break;
            }
            case 4:
                showMyReceipts();
                break;
            case 5:
                showMyOrderHistory();
                break;
            case 6:
                logout();
                std::cout << "You have been logged out.\n";
                return;
            default:
                std::cout << "Invalid choice. Please select 1 through 6.\n";
                break;
        }
    }
}
