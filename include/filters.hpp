#pragma once

#include <algorithm>
#include <functional>

#include "book.hpp"
#include "concepts.hpp"

namespace bookdb {
// auto filtered = filterBooks(db.begin(), db.end(), all_of(YearBetween(1900, 1999), RatingAbove(4.5)));

template <typename... Predicates>
auto all_of(Predicates... p) {
    return [p...](const Book &book) { return (... && p(book)); };
}

template <typename... Predicates>
auto any_of(Predicates... p) {
    return [p...](const Book &book) { return (... || p(book)); };
}

auto YearBetween(int from, int to) {
    return [=](const Book &book) { return book.year_ >= from && book.year_ <= to; };
}

auto RatingAbove(double rating) {
    return [=](const Book &book) { return book.rating_ >= rating; };
}

auto GenreIs(Genre genre) {
    return [=](const Book &book) { return book.genre_ == genre; };
}

template <BookIterator T, BookPredicate P>
auto filterBooks(T it1, T it2, P pred) {
    std::vector<std::reference_wrapper<const Book>> books;

    std::copy_if(it1, it2, std::back_inserter(books), pred);
    return books;
}
}  // namespace bookdb