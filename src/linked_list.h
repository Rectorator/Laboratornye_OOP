#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdexcept>
#include <utility>

#include "list.h"

template <typename T>
class LinkedList : public List<T> {
private:
    struct Node {
        T value;
        Node* previous;
        Node* next;

        explicit Node(T item)
            : value(std::move(item)), previous(nullptr), next(nullptr) {}
    };

    Node* first_;
    Node* last_;
    std::size_t count_;

    Node* nodeAt(std::size_t index) const {
        if (index >= count_) throw std::out_of_range("LinkedList index");
        if (index == count_ - 1) return last_;

        Node* node = first_;
        for (std::size_t i = 0; i < index; ++i) node = node->next;
        return node;
    }

public:
    LinkedList() : first_(nullptr), last_(nullptr), count_(0) {}

    ~LinkedList() override { clear(); }

    void append(T value) override {
        insert(count_, std::move(value));
    }

    void insert(std::size_t index, T value) override {
        if (index > count_) throw std::out_of_range("LinkedList insert index");

        Node* next = index == count_ ? nullptr : nodeAt(index);
        Node* previous = next ? next->previous : last_;
        Node* node = new Node(std::move(value));
        node->previous = previous;
        node->next = next;

        if (previous) previous->next = node;
        else first_ = node;

        if (next) next->previous = node;
        else last_ = node;

        ++count_;
    }

    void remove(std::size_t index) override {
        Node* node = nodeAt(index);

        if (node->previous) node->previous->next = node->next;
        else first_ = node->next;

        if (node->next) node->next->previous = node->previous;
        else last_ = node->previous;

        delete node;
        --count_;
    }

    std::size_t size() const override { return count_; }
    bool empty() const override { return count_ == 0; }
    T& at(std::size_t index) override { return nodeAt(index)->value; }
    const T& at(std::size_t index) const override { return nodeAt(index)->value; }

    void clear() override {
        while (first_) {
            Node* node = first_;
            first_ = first_->next;
            delete node;
        }
        last_ = nullptr;
        count_ = 0;
    }
};

#endif
