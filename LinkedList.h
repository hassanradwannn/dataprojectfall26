#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstddef>

template <typename T>
struct LinkedListNode {
    T data;
    LinkedListNode<T>* next;

    LinkedListNode(const T& value) : data(value), next(nullptr) {}
};

template <typename T>
class LinkedList {
public:
    using Node = LinkedListNode<T>;

protected:
    Node* head = nullptr;
    Node* tail = nullptr;
    std::size_t count = 0;

    void unlink(Node* prev, Node* cur) {
        if (prev == nullptr) {
            head = cur->next;
        } else {
            prev->next = cur->next;
        }
        if (tail == cur) {
            tail = prev;
        }
        delete cur;
        --count;
    }

public:
    LinkedList() = default;
    ~LinkedList() { clear(); }
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    bool isEmpty() const { return head == nullptr; }
    std::size_t size() const { return count; }
    const Node* getHead() const { return head; }

    void pushBack(const T& value) {
        Node* node = new Node(value);
        if (tail == nullptr) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
        ++count;
    }

    void clear() {
        while (head != nullptr) {
            Node* cur = head;
            head = head->next;
            delete cur;
        }
        tail = nullptr;
        count = 0;
    }
};

#endif
