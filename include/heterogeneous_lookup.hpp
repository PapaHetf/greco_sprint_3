#pragma once

#include "book.hpp"
#include <string_view>

namespace bookdb {

struct TransparentStringLess {
    using is_transparent = void;

    bool operator()(std::string_view lhs, std::string_view rhs) { return lhs < rhs; }

    bool operator()(std::string_view lhs, const std::string &rhs) { return lhs < rhs; }

    bool operator()(const std::string &lhs, std::string_view rhs) { return lhs < rhs; }
};

struct TransparentStringEqual {
    using is_transparent = void;

    bool operator()(std::string_view lhs, std::string_view rhs) { return lhs == rhs; }

    bool operator()(std::string_view lhs, const std::string &rhs) { return lhs < rhs; }

    bool operator()(const std::string &lhs, std::string_view rhs) { return lhs < rhs; }
};

struct TransparentStringHash {
    using is_transparent = void;
};

}  // namespace bookdb
