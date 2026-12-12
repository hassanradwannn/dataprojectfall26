#include "ProductList.h"
#include "CustomerList.h"
#include "OrdersList.h"
#include "AdminList.h"
#include "LinkedList.h"
#include <cassert>
#include <iostream>
#include <type_traits>

static_assert(std::is_base_of<LinkedList<Product>, ProductList>::value);
static_assert(std::is_base_of<LinkedList<Customer>, CustomerList>::value);
static_assert(std::is_base_of<LinkedList<Orders>, OrdersList>::value);
static_assert(std::is_base_of<LinkedList<Admin>, AdminList>::value);

struct Tracked {
    static int alive;
    int value;
    explicit Tracked(int v) : value(v) { ++alive; }
    Tracked(const Tracked& other) : value(other.value) { ++alive; }
    Tracked& operator=(const Tracked&) = default;
    ~Tracked() { --alive; }
};
int Tracked::alive = 0;

void testGenericList() {
    LinkedList<int> numbers;
    assert(numbers.isEmpty() && numbers.size() == 0);
    assert(!numbers.popFront() && !numbers.popBack());
    assert(!numbers.insert(1, 99) && numbers.at(0) == nullptr);
    numbers.pushBack(20);
    numbers.pushFront(10);
    assert(numbers.insert(1, 15));
    assert(numbers.insert(3, 30));
    assert(numbers.insert(0, 5));
    assert(numbers.size() == 5 && *numbers.at(2) == 15);
    assert(*numbers.find(20) == 20 && numbers.find(100) == nullptr);
    assert(numbers.updateIf([](int n) { return n == 15; }, 16));
    assert(!numbers.updateIf([](int n) { return n == 99; }, 16));
    const LinkedList<int>& readOnly = numbers;
    assert(*readOnly.at(2) == 16 && readOnly.at(5) == nullptr);
    assert(*readOnly.find(30) == 30);
    assert(readOnly.countIf([](int n) { return n >= 16; }) == 3);
    int sum = 0;
    readOnly.forEach([&](int n) { sum += n; });
    assert(sum == 81);
    assert(numbers.remove(16));
    assert(numbers.popBack());
    numbers.pushBack(40); // tail must point to the remaining last node
    assert(*numbers.at(3) == 40);
    assert(numbers.popFront() && *numbers.at(0) == 10);
    assert(numbers.removeAt(1) && *numbers.at(1) == 40);
    assert(!numbers.removeAt(2) && !numbers.remove(99));
    assert(numbers.removeIf([](int n) { return n == 40; }));
    assert(numbers.popBack() && numbers.isEmpty());
    numbers.pushBack(7);
    numbers.clear();
    numbers.clear();
    numbers.pushBack(8);
    assert(numbers.size() == 1 && *numbers.at(0) == 8);

    LinkedList<std::string> words;
    words.pushBack("hello");
    words.pushBack("hello"); // generic list allows duplicates
    assert(words.remove("hello") && words.size() == 1);
    assert(*words.find("hello") == "hello");

    // No default constructor or equality operator required for predicate operations.
    {
        LinkedList<Tracked> objects;
        objects.pushBack(Tracked(1));
        objects.pushFront(Tracked(2));
        assert(Tracked::alive == 2);
        assert(objects.findIf([](const Tracked& t) { return t.value == 1; }) != nullptr);
        assert(objects.removeIf([](const Tracked& t) { return t.value == 2; }));
        assert(Tracked::alive == 1);
    }
    assert(Tracked::alive == 0);
}

#ifdef TEST_STORE_LISTS
template <typename List, typename Entity, typename Add, typename Search,
          typename Update, typename Remove, typename GetID>
void testList(List& list, const Entity& first, const Entity& second,
              const Entity& third, const Entity& replacement, Add add,
              Search search, Update update, Remove remove, GetID getID) {
    static_assert(!std::is_copy_constructible<List>::value);
    static_assert(!std::is_copy_assignable<List>::value);

    const auto firstID = getID(first);
    const auto secondID = getID(second);
    const auto thirdID = getID(third);
    assert(list.isEmpty() && list.size() == 0 && list.getHead() == nullptr);
    assert(!add(Entity{}));
    assert(search(list, firstID) == nullptr);
    assert(!remove(firstID) && !update(firstID, first));

    assert(add(first) && add(second) && add(third));
    assert(!add(first) && list.size() == 3);
    const auto* head = list.getHead();
    assert(getID(head->data) == firstID);
    assert(getID(head->next->data) == secondID);
    assert(getID(head->next->next->data) == thirdID);
    assert(head->next->next->next == nullptr);
    assert(search(list, secondID) != nullptr);
    const List& readOnly = list;
    assert(search(readOnly, thirdID) != nullptr);
    assert(search(readOnly, "unknown") == nullptr);
    assert(!update(secondID, first));
    assert(update(secondID, replacement));
    assert(getID(*search(list, secondID)) == secondID);

    // Middle, tail, singleton/head and missing deletion.
    assert(remove(secondID) && search(list, secondID) == nullptr);
    assert(list.size() == 2 && getID(list.getHead()->next->data) == thirdID);
    assert(remove(thirdID) && list.getHead()->next == nullptr);
    assert(remove(firstID) && list.isEmpty());
    assert(!remove(firstID));

    // Remove head with successors and clear a nonempty list.
    assert(add(first) && add(second) && add(third));
    assert(remove(firstID) && getID(list.getHead()->data) == secondID);
    assert(list.size() == 2);
    list.clear();
    list.clear();
    assert(list.size() == 0 && list.getHead() == nullptr);
    assert(add(first)); // destructor also gets a populated list
}

int main() {
    testGenericList();
    Product p1("P1", "Cream", "Brand", 10, 5, "2028-01-01");
    Product p2("P2", "Soap", "Brand", 20, 6, "2028-01-01");
    Product p3("P3", "Oil", "Brand", 30, 7, "2028-01-01");
    Product p2updated = p2;
    p2updated.setStockQuantity(9);
    ProductList products;
    testList(products, p1, p2, p3, p2updated,
        [&](const Product& p) { return products.addProduct(p); },
        [](auto& l, const auto& id) { return l.searchProduct(id); },
        [&](const auto& id, const auto& p) { return products.updateProduct(id, p); },
        [&](const auto& id) { return products.deleteProduct(id); },
        [](const auto& p) { return p.getProductID(); });
    assert(products.addProduct(p2));
    assert(products.updateProduct("P2", p2updated));
    assert(products.searchProduct("P2")->getStockQuantity() == 9);

    Customer c1("C1", "One", "one", "pw");
    Customer c2("C2", "Two", "two", "pw");
    Customer c3("C3", "Three", "three", "pw");
    Customer c2updated = c2;
    c2updated.setName("Updated");
    CustomerList customers;
    testList(customers, c1, c2, c3, c2updated,
        [&](const Customer& c) { return customers.addCustomer(c); },
        [](auto& l, const auto& id) { return l.searchCustomer(id); },
        [&](const auto& id, const auto& c) { return customers.updateCustomer(id, c); },
        [&](const auto& id) { return customers.deleteCustomer(id); },
        [](const auto& c) { return c.getCustomerID(); });
    assert(customers.searchByUsername("one")->getCustomerID() == "C1");
    assert(static_cast<const CustomerList&>(customers).searchByUsername("missing") == nullptr);

    Admin a1("A1", "one", "pw");
    Admin a2("A2", "two", "pw");
    Admin a3("A3", "three", "pw");
    Admin a2updated = a2;
    a2updated.setPassword("updated");
    AdminList admins;
    testList(admins, a1, a2, a3, a2updated,
        [&](const Admin& a) { return admins.addAdmin(a); },
        [](auto& l, const auto& id) { return l.searchAdmin(id); },
        [&](const auto& id, const auto& a) { return admins.updateAdmin(id, a); },
        [&](const auto& id) { return admins.deleteAdmin(id); },
        [](const auto& a) { return a.getAdminID(); });
    assert(admins.searchByUsername("one")->getAdminID() == "A1");
    assert(static_cast<const AdminList&>(admins).searchByUsername("missing") == nullptr);

    Orders o1("O1", "C1", "P1", "Cream", "Brand", 5, 10, "2026-12-12", 2);
    Orders o2("O2", "C1", "P2", "Soap", "Brand", 2, 20, "2026-12-12", 2);
    Orders o3("O3", "C2", "P1", "Cream", "Brand", 1, 10, "2026-12-12", 1);
    Orders o2updated = o2;
    o2updated.setReturnedQuantity(1);
    OrdersList orders;
    testList(orders, o1, o2, o3, o2updated,
        [&](const Orders& o) { return orders.addOrders(o); },
        [](auto& l, const auto& id) { return l.searchOrders(id); },
        [&](const auto& id, const auto& o) { return orders.updateOrders(id, o); },
        [&](const auto& id) { return orders.deleteOrders(id); },
        [](const auto& o) { return o.getOrderID(); });
    assert(orders.addOrders(o2) && orders.addOrders(o3));
    assert(orders.countOrdersForCustomer("C1") == 2);
    assert(orders.countOrdersForCustomer("C2") == 1);
    assert(orders.countOrdersForCustomer("missing") == 0);
    assert(orders.hasOutstandingReturns("P1"));
    assert(!orders.hasOutstandingReturns("P2"));
    assert(orders.referencesProduct("P2"));
    assert(!orders.referencesProduct("missing"));
    orders.searchOrders("O1")->setReturnedQuantity(5);
    assert(!orders.hasOutstandingReturns("P1"));
    assert(orders.referencesProduct("P1"));

    std::cout << "PASS: generic LinkedList<T>, four store adapters and lookup helpers.\n";
}
#else
int main() {
    testGenericList();
    std::cout << "PASS: generic LinkedList<T>. Store list acceptance tests pending implementation.\n";
}
#endif
