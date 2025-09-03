#pragma once

#include "book.hpp"

namespace bookdb::comp {

struct LessByAuthor {
    bool operator()(const Book &b1, const Book &b2) const { return b1.author_ < b2.author_; }
};

struct GreaterByPopularity {
    bool operator()(const Book &b1, const Book &b2) const { return b1.read_count_ > b2.read_count_; }
};

struct GreaterByRating {
    bool operator()(const Book &b1, const Book &b2) const { return b1.rating_ > b2.rating_; }
};
}  // namespace bookdb::comp