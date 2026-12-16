#pragma once
#include <cstddef>

template <typename T>
class List {
public:
    virtual ~List() = default;
    virtual void pushBack(T value) = 0;
    virtual void insert(size_t index, T value) = 0;
    virtual void removeAt(size_t index) = 0;
    virtual size_t size() const = 0;
    virtual T& get(size_t index) = 0;
    virtual const T& get(size_t index) const = 0;
    virtual bool isEmpty() const = 0;
    virtual void clear() = 0;
};
