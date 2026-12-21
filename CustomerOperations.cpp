#include "StoreSystem.h"
#include "TextIO.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

std::string StoreSystem::generateCustomerID() const {
    // Group 07 customer IDs start at C0701.
    int maxSuffix = 700;

    for (const CustomerNode* current = customers.getHead(); current != nullptr; current = current->next) {
        const std::string& id = current->data.getCustomerID();
        if (id.size() > 1 && id[0] == 'C') {
            int suffix = 0;
            if (TextIO::parseInt(id.substr(1), suffix) && suffix > maxSuffix) {
                maxSuffix = suffix;
            }
        }
    }

    int nextSuffix = maxSuffix + 1;
    while (true) {
        std::ostringstream out;
        out << 'C' << std::setfill('0') << std::setw(4) << nextSuffix;
        const std::string candidate = out.str();
        if (customers.searchCustomer(candidate) == nullptr) {
            return candidate;
        }
        ++nextSuffix;
    }
}

bool StoreSystem::registerCustomer(const std::string& name,
                                   const std::string& username,
                                   const std::string& password) {
    if (!TextIO::isRecordText(name) ||
        !TextIO::isRecordText(username) ||
        !TextIO::isRecordText(password)) {
        std::cout << "Registration failed: name, username, and password must be non-empty "
                     "and cannot contain '|'.\n";
        return false;
    }

    if (customers.searchByUsername(username) != nullptr) {
        std::cout << "Registration failed: username '" << username << "' is already taken.\n";
        return false;
    }

    const std::string newID = generateCustomerID();
    Customer newCustomer(newID, name, username, password);
    if (!customers.addCustomer(newCustomer)) {
        std::cout << "Registration failed: could not add customer record.\n";
        return false;
    }

    if (!fileManager.saveCustomers(customers)) {
        customers.deleteCustomer(newID);
        std::cout << "Registration failed: could not save customer data to disk.\n";
        return false;
    }

    std::cout << "Registration successful! Your Customer ID is: " << newID << '\n';
    return true;
}

bool StoreSystem::loginCustomer(const std::string& username, const std::string& password) {
    if (username.empty() || password.empty()) {
        std::cout << "Sign-in failed: username and password are required.\n";
        return false;
    }

    Customer* customer = customers.searchByUsername(username);
    if (customer == nullptr || !customer->checkCredentials(username, password)) {
        std::cout << "Sign-in failed: invalid username or password.\n";
        return false;
    }

    currentAdminID.clear();
    currentCustomerID = customer->getCustomerID();
    std::cout << "Welcome back, " << customer->getName()
              << " (" << currentCustomerID << ")!\n";
    return true;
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
