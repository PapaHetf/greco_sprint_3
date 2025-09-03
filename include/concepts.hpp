#pragma once

#include <concepts>
#include <iterator>

#include "book.hpp"

namespace bookdb {

template <typename T>
concept SizeT = std::same_as<T, size_t>;

template <typename T, typename... Args>
concept CheckEmplaceBack = requires(T &c, Args &&...args) {
    { c.emplace_back(std::forward<Args>(args)...) };
};

template <typename T>
concept BookContainerLike = requires(T &container, const typename T::value_type &val) {
    requires std::same_as<typename T::value_type, bookdb::Book>;

    { container.push_back(val) };
    requires CheckEmplaceBack<T, typename T::value_type>;
    { container.clear() };
    { container.begin() } -> std::random_access_iterator;
    { container.end() } -> std::random_access_iterator;
    { container.back() } -> std::same_as<typename T::reference>;
};

template <typename T>
concept BookIterator = std::random_access_iterator<T> && std::same_as<std::iter_value_t<T>, bookdb::Book>;

template <typename S, typename I>
concept BookSentinel = std::sentinel_for<S, I>;

template <typename P>
concept BookPredicate = true;

template <typename C>
concept BookComparator = true;

}  // namespace bookdb