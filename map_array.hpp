#ifndef MAP_ARRAY_HPP
#define MAP_ARRAY_HPP

#include <algorithm>
#include <iterator>
#include <ranges>
#include <utility>
#include <vector>
#include <compare>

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

    explicit ArrayIterator(
        std::pair<Key, Value>* ptr = nullptr
    ) : ptr{ptr} {}

    ArrayIterator& operator++() {
        ++ptr;
        return *this;
    }

    ArrayIterator& operator--() {
        --ptr;
        return *this;
    }

    ArrayIterator operator++(int) {
        ArrayIterator old = *this;
        ++(*this);
        return old;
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

    std::pair<Key, Value>& operator*() const {
        return *ptr;
    }

    std::pair<Key, Value>* operator->() const {
        return ptr;
    }

    std::pair<Key, Value>& operator[](difference_type d) const {
        return ptr[d];
    }

		private:
    std::pair<Key, Value>* ptr;
	};


    using value_type = std::pair<Key, Value>;
    using iterator = ArrayIterator;

private:
    std::vector<std::pair<Key, Value>> data;
};

#endif
