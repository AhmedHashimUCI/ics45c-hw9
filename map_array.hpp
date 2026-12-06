#ifndef MAP_ARRAY_HPP
#define MAP_ARRAY_HPP

#include <algorithm>
#include <iterator>
#include <ranges>
#include <utility>
#include <vector>
#include <compare>
#include <cstddef>

template <typename Key, typename Value>
class MapArray {
public:
    class ArrayIterator {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = std::pair<Key, Value>;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;

        explicit ArrayIterator(pointer ptr = nullptr)
            : ptr{ptr} {}

        ArrayIterator& operator++() {
            ++ptr;
            return *this;
        }

        ArrayIterator operator++(int) {
            ArrayIterator old = *this;
            ++(*this);
            return old;
        }

        ArrayIterator& operator--() {
            --ptr;
            return *this;
        }

        ArrayIterator operator--(int) {
            ArrayIterator old = *this;
            --(*this);
            return old;
        }

        ArrayIterator& operator+=(difference_type d) {
            ptr += d;
            return *this;
        }

        ArrayIterator& operator-=(difference_type d) {
            ptr -= d;
            return *this;
        }

        friend ArrayIterator operator+(
            ArrayIterator it, difference_type d
        ) {
            it += d;
            return it;
        }

        friend ArrayIterator operator+(
            difference_type d, ArrayIterator it
        ) {
            it += d;
            return it;
        }

        friend ArrayIterator operator-(
            ArrayIterator it, difference_type d
        ) {
            it -= d;
            return it;
        }

        friend difference_type operator-(
            ArrayIterator lhs, ArrayIterator rhs
        ) {
            return lhs.ptr - rhs.ptr;
        }

        auto operator<=>(const ArrayIterator& other) const = default;

        reference operator*() const {
            return *ptr;
        }

        pointer operator->() const {
            return ptr;
        }

        reference operator[](difference_type d) const {
            return ptr[d];
        }

    private:
        pointer ptr;
    };

    using value_type = std::pair<Key, Value>;
    using iterator = ArrayIterator;
    using key_type = Key;
    using mapped_type = Value;

    MapArray() = default;

    ArrayIterator begin() {
        return ArrayIterator{data.data()};
    }

    ArrayIterator end() {
        return ArrayIterator{data.data() + data.size()};
    }

    Value& operator[](const Key& key) {
        auto it = std::ranges::lower_bound(
            data,
            key,
            {},
            &std::pair<Key, Value>::first
        );

        if (it == data.end() || it->first != key) {
            it = data.insert(it, {key, Value{}});
        }

        return it->second;
    }

private:
    std::vector<std::pair<Key, Value>> data;
};

#endif

