#pragma once

#include <algorithm>
#include <cstddef>
#include <flat_map>
#include <iterator>
#include <numeric>
#include <random>
#include <string_view>

#include "book.hpp"
#include "book_database.hpp"

#include <print>
#include <utility>
#include <vector>

namespace bookdb {

using refBooks = std::vector<std::reference_wrapper<const Book>>;

template <BookContainerLike T, typename Comparator = TransparentStringLess>
auto buildAuthorHistogramFlat(const BookDatabase<T> &cont, Comparator comp = {}) {
    std::flat_map<std::string_view, int, Comparator> authors_histogram(comp);

    std::for_each(cont.begin(), cont.end(), [&](const auto &book) { ++authors_histogram[book.author_]; });

    return authors_histogram;
}

template <BookIterator T>
auto calculateGenreRatings(T it1, T it2) {
    std::flat_map<Genre, std::pair<double, int>> ratings;
    std::flat_map<Genre, double> avarage_ratings;

    std::for_each(it1, it2, [&](const auto &book) {
        auto &pair = ratings[book.genre_];
        pair.first += book.rating_;
        ++pair.second;
    });

    for (const auto &[key, value_type] : ratings) {
        avarage_ratings[key] = value_type.first / static_cast<double>(value_type.second);
    }

    return avarage_ratings;
}

template <BookContainerLike T>
auto calculateAverageRating(const BookDatabase<T> &cont) {
    if (cont.GetBooks().empty()) {
        return 0.0;
    }
    auto res = std::transform_reduce(cont.begin(), cont.end(), 0.0, std::plus<double>(),
                                     [&](const auto &book) { return book.rating_; });
    return res / cont.size();
}

template <BookIterator T>
auto sampleRandomBooks(T it1, T it2, int count_book) {
    if (count_book < 1) {
        return refBooks{};
    }
    refBooks random_books;

    std::sample(it1, it2, std::back_inserter(random_books), count_book, std::mt19937{std::random_device{}()});
    return random_books;
}

template <BookContainerLike T, typename Comparator>
auto getTopNBy(BookDatabase<T> &cont, int count_book, Comparator comp) {
    if (count_book < 1) {
        return refBooks{};
    }

    if (static_cast<size_t>(count_book) > cont.size()) {
        count_book = cont.size();
    }

    std::nth_element(cont.begin(), cont.begin() + count_book, cont.end(), comp);

    refBooks top_books;
    std::copy_n(cont.begin(), count_book, std::back_inserter(top_books));

    return top_books;
}

}  // namespace bookdb
