#pragma once
#include "Node.h"
#include <stdexcept>
#include <iostream>

template <typename T>
class SinglyLinkedList {
private:
    std::shared_ptr<Node<T>> head;
    std::shared_ptr<Node<T>> tail;
    size_t length;

public:
    SinglyLinkedList() : head(nullptr), tail(nullptr), length(0) {}

    void push_front(const T& value) {
        auto newNode = std::make_shared<Node<T>>(value);
        newNode->next = head;
        head = newNode;
        if (!tail) {
            tail = head;
        }
        length++;
    }

    void push_back(const T& value) {
        auto newNode = std::make_shared<Node<T>>(value);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        length++;
    }

    void pop_front() {
        if (!head) {
            throw std::runtime_error("Cannot pop from an empty list!");
        }
        head = head->next;
        if (!head) {
            tail = nullptr;
        }
        length--;
    }

    void pop_back() {
        if (!head) {
            throw std::runtime_error("Cannot pop from an empty list!");
        }
        if (head == tail) {
            head = tail = nullptr;
        } else {
            auto current = head;
            while (current->next != tail) {
                current = current->next;
            }
            current->next = nullptr;
            tail = current;
        }
        length--;
    }

    T& operator[](size_t index) {
        if (index >= length) {
            throw std::out_of_range("Index out of bounds!");
        }
        auto current = head;
        for (size_t i = 0; i < index; ++i) {
            current = current->next;
        }
        return current->data;
    }

    void insert(size_t index, const T& value) {
        if (index > length) {
            throw std::out_of_range("Index out of bounds!");
        }
        if (index == 0) {
            push_front(value);
            return;
        }
        if (index == length) {
            push_back(value);
            return;
        }
        auto current = head;
        for (size_t i = 0; i < index - 1; ++i) {
            current = current->next;
        }
        auto newNode = std::make_shared<Node<T>>(value);
        newNode->next = current->next;
        current->next = newNode;
        length++;
    }

    void erase(size_t index) {
        if (index >= length) {
            throw std::out_of_range("Index out of bounds!");
        }
        if (index == 0) {
            pop_front();
            return;
        }
        if (index == length - 1) {
            pop_back();
            return;
        }
        auto current = head;
        for (size_t i = 0; i < index - 1; ++i) {
            current = current->next;
        }
        current->next = current->next->next;
        length--;
    }

    size_t size() const {
        return length;
    }

    bool empty() const {
        return length == 0;
    }

    int find(const T& value) const {
        auto current = head;
        int index = 0;
        while (current) {
            if (current->data == value) {
                return index;
            }
            current = current->next;
            index++;
        }
        return -1; 
    }

    void print() const {
        auto current = head;
        std::cout << "[ ";
        while (current) {
            std::cout << current->data;
            if (current->next) {
                std::cout << "\n  -> ";
            }
            current = current->next;
        }
        std::cout << " ]\n";
    }
};
