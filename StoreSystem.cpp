#include "StoreSystem.h"
#include "TextIO.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

static void checkMaxID(const std::string& id, char prefix, int& maxNum) {
    if (id.size() > 1 && id[0] == prefix) {
        int num = 0;
        if (TextIO::parseInt(id.substr(1), num) && num > maxNum) {
            maxNum = num;
        }
    }
}

std::string StoreSystem::generateID(char prefix, int startNum) const {
    int maxNum = startNum - 1;

    if (prefix == 'C') {
        for (const LinkedListNode<Customer>* cur = customers.getHead(); cur != nullptr; cur = cur->next) {
            checkMaxID(cur->data.getCustomerID(), prefix, maxNum);
        }
    } else if (prefix == 'O') {
        for (const LinkedListNode<Orders>* cur = orders.getHead(); cur != nullptr; cur = cur->next) {
            checkMaxID(cur->data.getOrderID(), prefix, maxNum);
        }
    } else if (prefix == 'P') {
        for (const LinkedListNode<Product>* cur = products.getHead(); cur != nullptr; cur = cur->next) {
            checkMaxID(cur->data.getProductID(), prefix, maxNum);
        }
        for (const LinkedListNode<Orders>* cur = orders.getHead(); cur != nullptr; cur = cur->next) {
            checkMaxID(cur->data.getProductID(), prefix, maxNum);
        }
    }

    std::ostringstream out;
    out << prefix << std::setfill('0') << std::setw(4) << (maxNum + 1);
    return out.str();
}

bool StoreSystem::setResult(bool ok, const std::string& msg) {
    lastMessage = msg;
    std::cout << msg << '\n';
    return ok;
}

void StoreSystem::run() {
    std::cout << "==================================================\n"
              << "      Cosmetics Store Management System\n"
              << "                   Group 07\n"
              << "==================================================\n";

    if (!loadData()) {
        std::cerr << "Startup aborted: could not load data files.\n"
                  << "Existing files were left untouched to prevent data loss.\n";
        return;
    }

    mainMenu();

    logout();
    if (!saveData()) {
        std::cerr << "Warning: failed to save one or more data files on exit.\n";
    } else {
        std::cout << "All store data saved successfully. Goodbye!\n";
    }
}

bool StoreSystem::loadData() {
    return fileManager.loadAll(products, customers, orders, admins);
}

bool StoreSystem::saveData() {
    return fileManager.saveAll(products, customers, orders, admins);
}

void StoreSystem::logout() {
    currentCustomerID.clear();
    currentAdminID.clear();
}

void StoreSystem::mainMenu() {
    while (true) {
        std::cout << "\n=================== MAIN MENU ====================\n"
                  << "  1. Customer Portal\n"
                  << "  2. Admin Portal\n"
                  << "  3. Exit\n"
                  << "==================================================\n"
                  << "Enter your choice: ";

        std::string input;
        if (!TextIO::readLine(std::cin, input)) {
            std::cout << "\nEnd of input detected. Exiting...\n";
            return;
        }

        int choice = 0;
        if (!TextIO::parseInt(input, choice)) {
            std::cout << "Invalid input. Please enter a number (1-3).\n";
            continue;
        }

        switch (choice) {
            case 1:
                customerPortal();
                break;
            case 2:
                adminPortal();
                break;
            case 3:
                return;
            default:
                std::cout << "Invalid choice. Please select 1, 2, or 3.\n";
                break;
        }
    }
}
