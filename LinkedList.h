#pragma once
#include "List.h"
#include <stdexcept>
#include <utility>

template <typename T>
class LinkedList : public List<T> {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(T val) : data(std::move(val)), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t count;

    Node* getNode(size_t index) const {
        if (index >= count) {
            throw std::out_of_range("Index out of range");
        }
        Node* current = head;
        for (size_t i = 0; i < index; ++i) {
            current = current->next;
        }
        return current;
    }

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    ~LinkedList() override {
        clear();
    }

    void pushBack(T value) override {
        Node* newNode = new Node(std::move(value));
        if (!tail) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        ++count;
    }

    void insert(size_t index, T value) override {
        if (index > count) {
            throw std::out_of_range("Index out of range");
        }
        if (index == count) {
            pushBack(std::move(value));
            return;
        }
        Node* newNode = new Node(std::move(value));
        if (index == 0) {
            newNode->next = head;
            if (head) head->prev = newNode;
            head = newNode;
            if (!tail) tail = newNode;
        } else {
            Node* target = getNode(index);
            newNode->prev = target->prev;
            newNode->next = target;
            if (target->prev) target->prev->next = newNode;
            target->prev = newNode;
        }
        ++count;
    }

    void removeAt(size_t index) override {
        Node* target = getNode(index);
        if (target->prev) {
            target->prev->next = target->next;
        } else {
            head = target->next;
        }
        if (target->next) {
            target->next->prev = target->prev;
        } else {
            tail = target->prev;
        }
        delete target;
        --count;
    }

    size_t size() const override {
        return count;
    }

    T& get(size_t index) override {
        return getNode(index)->data;
    }

    const T& get(size_t index) const override {
        return getNode(index)->data;
    }

    bool isEmpty() const override {
        return count == 0;
    }

    void clear() override {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        count = 0;
    }
};
