#include "ProductList.h"
#include "CustomerList.h"
#include "OrdersList.h"
#include "AdminList.h"
#include "LinkedList.h"
#include <cassert>
#include <iostream>

void testGenericList() {
    LinkedList<int> numbers;
    assert(numbers.isEmpty() && numbers.size() == 0 && numbers.getHead() == nullptr);
    numbers.pushBack(10);
    numbers.pushBack(20);
    numbers.pushBack(30);
    assert(!numbers.isEmpty() && numbers.size() == 3);
    assert(numbers.getHead()->data == 10);
    assert(numbers.getHead()->next->data == 20);
    assert(numbers.getHead()->next->next->data == 30);
    assert(numbers.getHead()->next->next->next == nullptr);
    numbers.clear();
    numbers.clear();
    assert(numbers.isEmpty() && numbers.size() == 0 && numbers.getHead() == nullptr);
    numbers.pushBack(40);
    assert(numbers.size() == 1 && numbers.getHead()->data == 40);
}

void testProductList() {
    Product p1("P1", "Cream", "Brand", 10, 5, "2028-01-01");
    Product p2("P2", "Soap", "Brand", 20, 6, "2028-01-01");
    Product p3("P3", "Oil", "Brand", 30, 7, "2028-01-01");
    Product p2Updated = p2;
    p2Updated.setStockQuantity(9);

    ProductList list;
    assert(list.isEmpty() && list.size() == 0);
    assert(!list.addProduct(Product()));
    assert(list.searchProduct("P1") == nullptr);
    assert(!list.deleteProduct("P1") && !list.updateProduct("P1", p1));

    assert(list.addProduct(p1) && list.addProduct(p2) && list.addProduct(p3));
    assert(!list.addProduct(p1) && list.size() == 3);
    assert(list.searchProduct("P2") != nullptr);
    assert(!list.updateProduct("P2", p1));
    assert(list.updateProduct("P2", p2Updated));
    assert(list.searchProduct("P2")->getStockQuantity() == 9);

    assert(list.deleteProduct("P2") && list.searchProduct("P2") == nullptr);
    assert(list.size() == 2 && list.getHead()->next->data.getProductID() == "P3");
    assert(list.deleteProduct("P3") && list.getHead()->next == nullptr);
    assert(list.deleteProduct("P1") && list.isEmpty());
    assert(!list.deleteProduct("P1"));

    assert(list.addProduct(p1) && list.addProduct(p2) && list.addProduct(p3));
    assert(list.deleteProduct("P1") && list.getHead()->data.getProductID() == "P2");
    list.clear();
    assert(list.isEmpty() && list.getHead() == nullptr);
}

void testCustomerList() {
    Customer c1("C1", "One", "one", "pw");
    Customer c2("C2", "Two", "two", "pw");
    Customer c3("C3", "Three", "three", "pw");
    Customer c2Updated = c2;
    c2Updated.setName("Updated");

    CustomerList list;
    assert(list.isEmpty() && list.size() == 0);
    assert(!list.addCustomer(Customer()));
    assert(list.searchCustomer("C1") == nullptr);
    assert(!list.deleteCustomer("C1") && !list.updateCustomer("C1", c1));

    assert(list.addCustomer(c1) && list.addCustomer(c2) && list.addCustomer(c3));
    assert(!list.addCustomer(c1) && list.size() == 3);
    assert(list.searchByUsername("one")->getCustomerID() == "C1");
    assert(list.searchByUsername("missing") == nullptr);
    assert(!list.updateCustomer("C2", c1));
    assert(list.updateCustomer("C2", c2Updated));
    assert(list.searchCustomer("C2")->getName() == "Updated");

    assert(list.deleteCustomer("C2") && list.searchCustomer("C2") == nullptr);
    assert(list.deleteCustomer("C1") && list.getHead()->data.getCustomerID() == "C3");
    assert(list.deleteCustomer("C3") && list.isEmpty());
}

void testAdminList() {
    Admin a1("A1", "one", "pw");
    Admin a2("A2", "two", "pw");
    Admin a3("A3", "three", "pw");
    Admin a2Updated = a2;
    a2Updated.setPassword("updated");

    AdminList list;
    assert(list.isEmpty() && list.size() == 0);
    assert(!list.addAdmin(Admin()));
    assert(list.searchAdmin("A1") == nullptr);
    assert(!list.deleteAdmin("A1") && !list.updateAdmin("A1", a1));

    assert(list.addAdmin(a1) && list.addAdmin(a2) && list.addAdmin(a3));
    assert(!list.addAdmin(a1) && list.size() == 3);
    assert(list.searchByUsername("one")->getAdminID() == "A1");
    assert(list.searchByUsername("missing") == nullptr);
    assert(!list.updateAdmin("A2", a1));
    assert(list.updateAdmin("A2", a2Updated));
    assert(list.searchAdmin("A2")->getPassword() == "updated");

    assert(list.deleteAdmin("A2") && list.searchAdmin("A2") == nullptr);
    assert(list.deleteAdmin("A1") && list.getHead()->data.getAdminID() == "A3");
    assert(list.deleteAdmin("A3") && list.isEmpty());
}

void testOrdersList() {
    Orders o1("O1", "C1", "P1", "Cream", "Brand", 5, 10, "2026-12-12", 2);
    Orders o2("O2", "C1", "P2", "Soap", "Brand", 2, 20, "2026-12-12", 2);
    Orders o3("O3", "C2", "P1", "Cream", "Brand", 1, 10, "2026-12-12", 1);
    Orders o2Updated = o2;
    o2Updated.setReturnedQuantity(1);

    OrdersList list;
    assert(list.isEmpty() && list.size() == 0);
    assert(!list.addOrders(Orders()));
    assert(list.searchOrders("O1") == nullptr);
    assert(!list.deleteOrders("O1") && !list.updateOrders("O1", o1));

    assert(list.addOrders(o1) && list.addOrders(o2) && list.addOrders(o3));
    assert(!list.addOrders(o1) && list.size() == 3);
    assert(!list.updateOrders("O2", o1));
    assert(list.updateOrders("O2", o2Updated));
    assert(list.searchOrders("O2")->getReturnedQuantity() == 1);

    assert(list.countOrdersForCustomer("C1") == 2);
    assert(list.countOrdersForCustomer("C2") == 1);
    assert(list.countOrdersForCustomer("missing") == 0);
    assert(list.hasOutstandingReturns("P1"));
    assert(list.hasOutstandingReturns("P2"));
    assert(list.referencesProduct("P2"));
    assert(!list.referencesProduct("missing"));

    list.searchOrders("O1")->setReturnedQuantity(5);
    assert(!list.hasOutstandingReturns("P1"));
    assert(list.referencesProduct("P1"));

    assert(list.deleteOrders("O2") && list.searchOrders("O2") == nullptr);
    assert(list.deleteOrders("O1") && list.getHead()->data.getOrderID() == "O3");
    assert(list.deleteOrders("O3") && list.isEmpty());
}

int main() {
    testGenericList();
    testProductList();
    testCustomerList();
    testAdminList();
    testOrdersList();
    std::cout << "PASS: all linked list tests passed.\n";
    return 0;
}
