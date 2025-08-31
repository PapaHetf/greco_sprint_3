#pragma once

#include <cstddef>
#include <format>
#include <iterator>
#include <print>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

#include "book.hpp"
#include "concepts.hpp"
#include "heterogeneous_lookup.hpp"

namespace bookdb {

template <BookContainerLike BookContainer = std::vector<Book>>
class BookDatabase {
public:
    using AuthorContainer = std::unordered_set<std::string>;
    using iterator = typename BookContainer::iterator;
    using const_iterator = typename BookContainer::const_iterator;
    using value_type = typename BookContainer::value_type;

    BookDatabase() = default;

    BookDatabase(std::initializer_list<Book> list_books) : books_(list_books) {}

    void Clear() {
        books_.clear();
        authors_.clear();
    }

    void EmplaceBack(std::string title, std::string author, int year, Genre genre, double rating, int read_count) {
        auto [it, state] = authors_.emplace(author);
        auto &ref = books_.emplace_back(genre);
        ref.title_ = title;
        ref.author_ = *it;
        ref.year_ = year;
        ref.rating_ = rating;
        ref.read_count_ = read_count;
    }

    size_t size() const { return books_.size(); }

    const BookContainer &GetBooks() const { return books_; }

    const AuthorContainer &GetAuthors() const { return authors_; }

    iterator begin() { return books_.begin(); }

    iterator end() { return books_.end(); }

    const_iterator begin() const { return books_.begin(); }

    const_iterator end() const { return books_.end(); }

    void PushBack(const value_type &value) { books_.push_back(value); }
    /*
    template <typename... Args>
    void EmplaceBack(Args &&...args) {
        books_.emplace_back(std::forward<Args>(args)...);

        authors_.emplace(books_.back().author_);
    }*/

private:
    BookContainer books_;
    AuthorContainer authors_;
};

}  // namespace bookdb

namespace std {
template <>
struct formatter<bookdb::BookDatabase<std::vector<bookdb::Book>>> {
    template <typename FormatContext>
    auto format(const bookdb::BookDatabase<std::vector<bookdb::Book>> &db, FormatContext &fc) const {
        format_to(fc.out(), "BookDatabase (size = {}): ", db.size());

        format_to(fc.out(), "Books:\n");
        for (const auto &book : db.GetBooks()) {
            format_to(fc.out(), "- {}\n", book);
        }

        format_to(fc.out(), "Authors:\n");
        for (const auto &author : db.GetBooks()) {
            format_to(fc.out(), "- {}\n", author.author_);
        }

        return fc.out();
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};
}  // namespace std
