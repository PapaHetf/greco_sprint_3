#pragma once

#include <array>
#include <cstddef>
#include <format>
#include <stdexcept>
#include <string_view>

namespace bookdb {

enum class Genre { Fiction, NonFiction, SciFi, Biography, Mystery, Classic, Novel, Unknown };

constexpr Genre GenreFromString(std::string_view s) {
    constexpr std::array genres = {std::pair{"Fiction", Genre::Fiction}, std::pair{"NonFiction", Genre::NonFiction},
                                   std::pair{"SciFi", Genre::SciFi},     std::pair{"Biography", Genre::Biography},
                                   std::pair{"Mystery", Genre::Mystery}, std::pair{"Classic", Genre::Classic},
                                   std::pair{"Novel", Genre::Novel}};

    auto it = std::find_if(genres.begin(), genres.end(), [&](const auto &pairs) { return pairs.first == s; });
    return it != genres.end() ? it->second : Genre::Unknown;
}

struct Book {
    std::string_view author_;
    std::string title_;

    int year_;
    Genre genre_;
    double rating_;
    int read_count_;

    constexpr Book(Genre genre) : genre_(genre) {}

    constexpr Book(std::string_view genre) : genre_(GenreFromString(genre)) {}

    constexpr Book(std::string title, std::string_view author, int year, Genre genre, double rating, int read_count)
        : author_(author), title_(title), year_(year), genre_(genre), rating_(rating), read_count_(read_count) {}

    bool operator<=>(const Book &other) const = default;
};
}  // namespace bookdb

namespace std {
template <>
struct formatter<bookdb::Genre, char> {
    template <typename FormatContext>
    auto format(const bookdb::Genre g, FormatContext &fc) const {
        std::string genre_str;

        // clang-format off
        using bookdb::Genre;
        switch (g) {
            case Genre::Fiction:    genre_str = "Fiction"; break;
            case Genre::Mystery:    genre_str = "Mystery"; break;
            case Genre::NonFiction: genre_str = "NonFiction"; break;
            case Genre::SciFi:      genre_str = "SciFi"; break;
            case Genre::Biography:  genre_str = "Biography"; break;
            case Genre::Classic: genre_str = "Classic"; break;
            case Genre::Novel: genre_str = "Novel"; break;
            case Genre::Unknown:    genre_str = "Unknown"; break;
            default:
                throw logic_error{"Unsupported bookdb::Genre"};
            }
        // clang-format on
        return format_to(fc.out(), "{}", genre_str);
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

template <>
struct formatter<bookdb::Book, char> {
    template <typename FormatContext>
    auto format(const bookdb::Book b, FormatContext &fc) const {
        return format_to(fc.out(), "\"{}\" - {},  published in {}, genre {}", b.title_, b.author_, b.year_, b.genre_);
    }

    constexpr auto parse(format_parse_context &ctx) { return ctx.begin(); }
};

}  // namespace std
