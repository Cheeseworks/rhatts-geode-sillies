#pragma once

#include <concepts>

namespace cw {
    template <typename T>
    concept Number = std::integral<T> || std::floating_point<T>;

    template <class T>
    concept Enum = std::is_enum_v<T>;
};