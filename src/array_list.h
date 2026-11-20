#ifndef ARRAY_LIST_H
#define ARRAY_LIST_H

#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

#include "list.h"

template <typename T>
class ArrayList : public List<T> {
private:
    std::unique_ptr<T[]> data_;
    std::size_t count_;
    std::size_t capacity_;

    void grow() {
        const std::size_t maxCapacity = std::numeric_limits<std::size_t>::max() / sizeof(T);
        if (capacity_ > maxCapacity / 2) throw std::length_error("ArrayList is too large");
        const std::size_t newCapacity = capacity_ * 2;
        std::unique_ptr<T[]> newData(new T[newCapacity]{});
        for (std::size_t i = 0; i < count_; ++i) {
            newData[i] = std::move_if_noexcept(data_[i]);
        }
        data_ = std::move(newData);
        capacity_ = newCapacity;
    }

public:
    ArrayList() : data_(new T[8]{}), count_(0), capacity_(8) {}

    void append(T value) override {
        insert(count_, std::move(value));
    }

    void insert(std::size_t index, T value) override {
        if (index > count_) throw std::out_of_range("ArrayList insert index");
        if (count_ == capacity_) grow();

        for (std::size_t i = count_; i > index; --i) {
            data_[i] = std::move(data_[i - 1]);
        }
        data_[index] = std::move(value);
        ++count_;
    }

    void remove(std::size_t index) override {
        if (index >= count_) throw std::out_of_range("ArrayList remove index");

        for (std::size_t i = index; i + 1 < count_; ++i) {
            data_[i] = std::move(data_[i + 1]);
        }
        --count_;
        data_[count_] = T{};
    }

    std::size_t size() const override { return count_; }
    bool empty() const override { return count_ == 0; }

    T& at(std::size_t index) override {
        if (index >= count_) throw std::out_of_range("ArrayList index");
        return data_[index];
    }

    const T& at(std::size_t index) const override {
        if (index >= count_) throw std::out_of_range("ArrayList index");
        return data_[index];
    }

    void clear() override {
        for (std::size_t i = 0; i < count_; ++i) data_[i] = T{};
        count_ = 0;
    }
};

#endif
