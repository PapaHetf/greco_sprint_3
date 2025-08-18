#pragma once

#include <concepts>
#include <iterator>

#include "book.hpp"

namespace bookdb {

template <typename T>
concept BookContainerLike = requires(T &container) {
    requires std::same_as<typename T::value_type, bookdb::Book>;

    { container.emplace_back() };
    { container.clear() };
    { container.begin() } -> std::random_access_iterator;
    { container.end() } -> std::random_access_iterator;
};

template <typename T>
concept BookIterator = std::random_access_iterator<T>;

template <typename S, typename I>
concept BookSentinel = true;

template <typename P>
concept BookPredicate = true;

template <typename C>
concept BookComparator = true;

}  // namespace bookdb