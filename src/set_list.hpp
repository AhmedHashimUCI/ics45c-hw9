#ifndef SET_LIST_HPP
#define SET_LIST_HPP

#include <algorithm>
#include <functional>
#include <iterator>
#include <memory>
#include <ranges>

template <typename T>
class SetList {
    struct ListNode {
        T data;
        std::shared_ptr<ListNode> next;
    };

public:
    class ListIterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        explicit ListIterator(
            std::shared_ptr<ListNode> ptr = nullptr
        ) : ptr{ptr} {}

        ListIterator& operator++() {
            ptr = ptr->next;
            return *this;
        }

        ListIterator operator++(int) {
            ListIterator old = *this;
            ++(*this);
            return old;
        }

        T& operator*() const {
            return ptr->data;
        }

        T* operator->() const {
            return &ptr->data;
        }

        bool operator==(const ListIterator& other) const = default;

    private:
        std::shared_ptr<ListNode> ptr;
    };

    using value_type = T;
    using iterator = ListIterator;

    SetList() = default;

    template <std::ranges::input_range Rng>
    explicit SetList(Rng&& rng) {
        for (auto&& value : rng) {
            insert(value);
        }
    }

    ListIterator begin() {
        return ListIterator{head};
    }

    ListIterator end() {
        return ListIterator{nullptr};
    }

    bool contains(const T& value) {
        return std::ranges::find(*this, value) != end();
    }

    ListIterator insert(T value) {
        auto it = std::ranges::find(*this, value);

        if (it != end()) {
            return it;
        }

        head = std::make_shared<ListNode>(
            ListNode{value, head}
        );

        return begin();
    }

private:
    std::shared_ptr<ListNode> head = nullptr;
};

#endif
