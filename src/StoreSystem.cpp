#include "StoreSystem.h"
#include <iostream>

void StoreSystem::run() {
    // TODO(member 5): load -> mainMenu -> save (only if safe) -> automatic cleanup.
    // Do not read/write user data until persistence is implemented.
    std::cout << "Cosmetics Store - Group 07\n"
              << "Class skeleton ready. Business operations are not implemented yet.\n";
}
bool StoreSystem::loadData() {
    // TODO(member 5): delegate to FileManager and handle errors.
    return false;
}
bool StoreSystem::saveData() {
    // TODO(member 5): delegate to FileManager and handle errors.
    return false;
}
void StoreSystem::logout() {
    currentCustomerID.clear();
    currentAdminID.clear();
}
void StoreSystem::mainMenu() {
    // TODO(member 5): customer portal / admin portal / exit loop.
}
