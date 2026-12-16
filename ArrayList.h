#pragma once
#include "List.h"
#include <stdexcept>
#include <utility>

template <typename T>
class ArrayList : public List<T> {
private:
    T* data;
    size_t capacity;
    size_t count;

    void resize(size_t newCapacity) {
        T* newData = new T[newCapacity];
        for (size_t i = 0; i < count; ++i) {
            newData[i] = std::move(data[i]);
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    ArrayList(size_t initialCapacity = 8)
        : data(new T[initialCapacity]), capacity(initialCapacity), count(0) {}

    ArrayList(const ArrayList&) = delete;
    ArrayList& operator=(const ArrayList&) = delete;

    ~ArrayList() override {
        delete[] data;
    }

    void pushBack(T value) override {
        if (count == capacity) {
            resize(capacity * 2);
        }
        data[count++] = std::move(value);
    }

    void insert(size_t index, T value) override {
        if (index > count) {
            throw std::out_of_range("Index out of range");
        }
        if (count == capacity) {
            resize(capacity * 2);
        }
        for (size_t i = count; i > index; --i) {
            data[i] = std::move(data[i - 1]);
        }
        data[index] = std::move(value);
        ++count;
    }

    void removeAt(size_t index) override {
        if (index >= count) {
            throw std::out_of_range("Index out of range");
        }
        for (size_t i = index; i + 1 < count; ++i) {
            data[i] = std::move(data[i + 1]);
        }
        --count;
    }

    size_t size() const override {
        return count;
    }

    T& get(size_t index) override {
        if (index >= count) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    const T& get(size_t index) const override {
        if (index >= count) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    bool isEmpty() const override {
        return count == 0;
    }

    void clear() override {
        count = 0;
    }
};
