#ifndef LIST_H
#define LIST_H

#include <cstddef>

template <typename T>
class List {
public:
    List() = default;
    virtual ~List() = default;

    List(const List&) = delete;
    List& operator=(const List&) = delete;

    virtual void append(T value) = 0;
    virtual void insert(std::size_t index, T value) = 0;
    virtual void remove(std::size_t index) = 0;
    virtual std::size_t size() const = 0;
    virtual bool empty() const = 0;
    virtual T& at(std::size_t index) = 0;
    virtual const T& at(std::size_t index) const = 0;
    virtual void clear() = 0;
};

#endif
