#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstddef>
#include <iostream>
#include <stdexcept>

template <typename T>
struct Node {
    T data;
    Node* next;

    Node(const T& val, Node* nextNode = nullptr)
        : data(val), next(nextNode) {}
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    std::size_t count;

public:
    LinkedList() : head(nullptr), count(0) {}

    ~LinkedList() {
        clear();
    }

    // Capacity
    bool isEmpty() const { return count == 0; }
    std::size_t size() const { return count; }

    // Element Access
    T& get(std::size_t index) {
        if (index >= count) throw std::out_of_range("Index out of range");
        Node<T>* curr = head;
        for (std::size_t i = 0; i < index; ++i) {
            curr = curr->next;
        }
        return curr->data;
    }

    const T& get(std::size_t index) const {
        if (index >= count) throw std::out_of_range("Index out of range");
        Node<T>* curr = head;
        for (std::size_t i = 0; i < index; ++i) {
            curr = curr->next;
        }
        return curr->data;
    }

    T& front() {
        if (isEmpty()) throw std::out_of_range("List is empty");
        return head->data;
    }

    T& back() {
        if (isEmpty()) throw std::out_of_range("List is empty");
        return get(count - 1);
    }

    // Add to the beginning
    void pushFront(const T& val) {
        head = new Node<T>(val, head);
        ++count;
    }

    // Add to the end
    void pushBack(const T& val) {
        Node<T>* newNode = new Node<T>(val);
        if (head == nullptr) {
            head = newNode;
        } else {
            Node<T>* curr = head;
            while (curr->next != nullptr) {
                curr = curr->next;
            }
            curr->next = newNode;
        }
        ++count;
    }

    // Insert at a specific index
    void insert(std::size_t index, const T& val) {
        if (index > count) throw std::out_of_range("Index out of range");
        if (index == 0) {
            pushFront(val);
            return;
        }
        Node<T>* prev = head;
        for (std::size_t i = 0; i < index - 1; ++i) {
            prev = prev->next;
        }
        prev->next = new Node<T>(val, prev->next);
        ++count;
    }

    // Remove first element
    void popFront() {
        if (isEmpty()) throw std::out_of_range("List is empty");
        Node<T>* temp = head;
        head = head->next;
        delete temp;
        --count;
    }

    // Remove last element
    void popBack() {
        if (isEmpty()) throw std::out_of_range("List is empty");
        if (count == 1) {
            delete head;
            head = nullptr;
        } else {
            Node<T>* curr = head;
            while (curr->next->next != nullptr) {
                curr = curr->next;
            }
            delete curr->next;
            curr->next = nullptr;
        }
        --count;
    }

    // Delete first occurrence of a value
    void remove(const T& val) {
        if (head == nullptr) return;

        if (head->data == val) {
            popFront();
            return;
        }

        Node<T>* curr = head;
        while (curr->next != nullptr && curr->next->data != val) {
            curr = curr->next;
        }

        if (curr->next != nullptr) {
            Node<T>* toDelete = curr->next;
            curr->next = curr->next->next;
            delete toDelete;
            --count;
        }
    }

    // Delete node at a specific index
    void erase(std::size_t index) {
        if (index >= count) throw std::out_of_range("Index out of range");
        if (index == 0) {
            popFront();
            return;
        }
        Node<T>* prev = head;
        for (std::size_t i = 0; i < index - 1; ++i) {
            prev = prev->next;
        }
        Node<T>* toDelete = prev->next;
        prev->next = toDelete->next;
        delete toDelete;
        --count;
    }

    // Check if value exists
    bool search(const T& val) const {
        Node<T>* curr = head;
        while (curr != nullptr) {
            if (curr->data == val) return true;
            curr = curr->next;
        }
        return false;
    }

    // Reverse the list in-place
    void reverse() {
        Node<T>* prev = nullptr;
        Node<T>* curr = head;
        while (curr != nullptr) {
            Node<T>* nextNode = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextNode;
        }
        head = prev;
    }

    // Delete all nodes
    void clear() {
        while (head != nullptr) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;
    }

    // Display via print()
    void print() const {
        Node<T>* curr = head;
        while (curr != nullptr) {
            std::cout << curr->data << " -> ";
            curr = curr->next;
        }
        std::cout << "NULL\n";
    }

    // Display via std::cout << list
    friend std::ostream& operator<<(std::ostream& os, const LinkedList<T>& list) {
        Node<T>* curr = list.head;
        os << "[";
        while (curr != nullptr) {
            os << curr->data;
            if (curr->next != nullptr) os << " -> ";
            curr = curr->next;
        }
        os << "]";
        return os;
    }
};

#endif