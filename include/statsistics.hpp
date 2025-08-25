#pragma once

#include <algorithm>
#include <flat_map>
#include <iterator>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string_view>

#include "book.hpp"
#include "book_database.hpp"

#include <print>
#include <utility>
#include <vector>

namespace bookdb {

template <BookContainerLike T, typename Comparator = TransparentStringLess>
auto buildAuthorHistogramFlat(const BookDatabase<T> &cont, Comparator comp = {}) {
    std::flat_map<std::string_view, int, Comparator> authors_histogram;

    std::for_each(cont.begin(), cont.end(), [&](const auto &book) { ++authors_histogram[book.author_]; });

    return authors_histogram;
}

template <BookIterator T>
auto calculateGenreRatings(T it1, T it2) {
    std::flat_map<Genre, std::pair<double, double>> ratings;
    std::flat_map<Genre, double> avarage_ratings;

    std::for_each(it1, it2, [&](const auto &book) {
        auto &pair = ratings[book.genre_];
        pair.first += book.rating_;
        pair.second += 1.0;
    });

    for (const auto &[key, value_type] : ratings) {
        avarage_ratings[key] = value_type.first / value_type.second;
    }

    return avarage_ratings;
}

template <BookContainerLike T>
auto calculateAverageRating(const BookDatabase<T> &cont) {
    int count_book = 0;
    auto res = std::accumulate(cont.begin(), cont.end(), 0.0, [&](double sum, const auto &book) {
        ++count_book;
        return sum + book.rating_;
    });
    return res / count_book;
}
}  // namespace bookdb
