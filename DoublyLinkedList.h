#pragma once
#include "Node.h"
#include <stdexcept>
#include <iostream>

template <typename T>
class DoublyLinkedList {
private:
    std::shared_ptr<Node<T>> head;
    std::shared_ptr<Node<T>> tail;
    size_t length;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), length(0) {}

    void push_front(const T& value) {
        auto newNode = std::make_shared<Node<T>>(value);
        if (!head) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        length++;
    }

    void push_back(const T& value) {
        auto newNode = std::make_shared<Node<T>>(value);
        if (!tail) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        length++;
    }

    void pop_front() {
        if (!head) {
            throw std::runtime_error("Cannot pop from an empty list!");
        }
        if (head == tail) {
            head = tail = nullptr;
        } else {
            head = head->next;
            head->prev.reset();
        }
        length--;
    }

    void pop_back() {
        if (!tail) {
            throw std::runtime_error("Cannot pop from an empty list!");
        }
        if (head == tail) {
            head = tail = nullptr;
        } else {
            auto newTail = tail->prev.lock();
            newTail->next = nullptr;
            tail = newTail;
        }
        length--;
    }

    T& operator[](size_t index) {
        if (index >= length) {
            throw std::out_of_range("Index out of bounds!");
        }
        auto current = head;
        if (index > length / 2) {
            current = tail;
            for (size_t i = length - 1; i > index; --i) {
                current = current->prev.lock();
            }
        } else {
            for (size_t i = 0; i < index; ++i) {
                current = current->next;
            }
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
        for (size_t i = 0; i < index; ++i) {
            current = current->next;
        }
        auto newNode = std::make_shared<Node<T>>(value);
        auto previous = current->prev.lock();

        newNode->next = current;
        newNode->prev = previous;
        previous->next = newNode;
        current->prev = newNode;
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
        for (size_t i = 0; i < index; ++i) {
            current = current->next;
        }
        
        auto previous = current->prev.lock();
        auto nextNode = current->next;

        previous->next = nextNode;
        nextNode->prev = previous;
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
        std::cout << "[ \n  ";
        while (current) {
            std::cout << current->data;
            if (current->next) {
                std::cout << "\n  <==> \n  ";
            }
            current = current->next;
        }
        std::cout << "\n]\n";
    }
};
