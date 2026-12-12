#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstddef>

// Generic singly linked node. No store-specific fields or STL containers.
template <typename T>
struct LinkedListNode {
    T data;
    LinkedListNode<T>* next;
    explicit LinkedListNode(const T& value) : data(value), next(nullptr) {}
};

// Owns its nodes. T can be any copyable value type.
// Borrowed data/node pointers remain valid until their node is erased or cleared.
template <typename T>
class LinkedList {
public:
    using Node = LinkedListNode<T>;

private:
    Node* head = nullptr;
    Node* tail = nullptr;
    std::size_t count = 0;

public:
    LinkedList() = default;
    ~LinkedList() { clear(); }
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    bool isEmpty() const { return head == nullptr; }
    std::size_t size() const { return count; }
    const Node* getHead() const { return head; }

    void pushFront(const T& value) {
        Node* node = new Node(value);
        node->next = head;
        head = node;
        if (tail == nullptr) tail = node;
        ++count;
    }

    void pushBack(const T& value) {
        Node* node = new Node(value);
        if (tail == nullptr) head = node;
        else tail->next = node;
        tail = node;
        ++count;
    }

    // Zero-based index; count is a valid insertion position.
    bool insert(std::size_t index, const T& value) {
        if (index > count) return false;
        if (index == 0) { pushFront(value); return true; }
        if (index == count) { pushBack(value); return true; }
        Node* previous = head;
        for (std::size_t i = 1; i < index; ++i) previous = previous->next;
        Node* node = new Node(value);
        node->next = previous->next;
        previous->next = node;
        ++count;
        return true;
    }

    T* at(std::size_t index) {
        if (index >= count) return nullptr;
        Node* current = head;
        for (std::size_t i = 0; i < index; ++i) current = current->next;
        return &current->data;
    }

    const T* at(std::size_t index) const {
        if (index >= count) return nullptr;
        const Node* current = head;
        for (std::size_t i = 0; i < index; ++i) current = current->next;
        return &current->data;
    }

    // Predicates take const T& and return bool; no operator== required.
    template <typename Predicate>
    T* findIf(Predicate matches) {
        for (Node* current = head; current != nullptr; current = current->next) {
            if (matches(static_cast<const T&>(current->data))) return &current->data;
        }
        return nullptr;
    }

    template <typename Predicate>
    const T* findIf(Predicate matches) const {
        for (const Node* current = head; current != nullptr; current = current->next) {
            if (matches(current->data)) return &current->data;
        }
        return nullptr;
    }

    // Equality-based convenience operations for types defining operator==.
    T* find(const T& value) {
        return findIf([&](const T& item) { return item == value; });
    }
    const T* find(const T& value) const {
        return findIf([&](const T& item) { return item == value; });
    }

    template <typename Predicate>
    bool updateIf(Predicate matches, const T& replacement) {
        T* item = findIf(matches);
        if (item == nullptr) return false;
        *item = replacement;
        return true;
    }

    template <typename Predicate>
    bool removeIf(Predicate matches) {
        Node* previous = nullptr;
        Node* current = head;
        while (current != nullptr) {
            if (matches(static_cast<const T&>(current->data))) {
                unlink(previous, current);
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    bool remove(const T& value) {
        return removeIf([&](const T& item) { return item == value; });
    }

    bool removeAt(std::size_t index) {
        if (index >= count) return false;
        Node* previous = nullptr;
        Node* current = head;
        for (std::size_t i = 0; i < index; ++i) {
            previous = current;
            current = current->next;
        }
        unlink(previous, current);
        return true;
    }

    bool popFront() { return removeAt(0); }
    bool popBack() { return count != 0 && removeAt(count - 1); }

    template <typename Predicate>
    std::size_t countIf(Predicate matches) const {
        std::size_t result = 0;
        for (const Node* current = head; current != nullptr; current = current->next) {
            if (matches(current->data)) ++result;
        }
        return result;
    }

    template <typename Visitor>
    void forEach(Visitor visit) const {
        for (const Node* current = head; current != nullptr; current = current->next) {
            visit(current->data);
        }
    }

    void clear() {
        while (head != nullptr) {
            Node* removed = head;
            head = head->next;
            delete removed;
        }
        tail = nullptr;
        count = 0;
    }

private:
    void unlink(Node* previous, Node* current) {
        if (previous == nullptr) head = current->next;
        else previous->next = current->next;
        if (tail == current) tail = previous;
        delete current;
        --count;
    }
};

#endif
