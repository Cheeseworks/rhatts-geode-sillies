#pragma once

#include "../ns.hpp"

#include "../Macros.h"

#include "../util.hpp"

#include "../base/concepts.hpp"

#include <Geode/utils/string.hpp>

namespace cw {
    template <Number T>
    std::string fmtNum(T num, std::optional<size_t> precision = std::nullopt, bool trimZero = true) {
        if constexpr (std::is_floating_point_v<T>) {
            if (precision.has_value()) {
                auto s = fmt::format("{:.{}f}", num, *precision);
                if (*precision <= 0) return s;

                if (trimZero && s.find('.') != std::string::npos) {
                    s.erase(s.find_last_not_of('0') + 1);
                    if (s.back() == '.') s.pop_back();
                }

                return s;
            }
        }

        return fmt::to_string(num);
    }

    namespace str {
        using namespace geode::utils::string;

        inline constexpr auto isOnOff(bool on) {
            return on ? "ON" : "OFF";
        }

        namespace plurals {
            std::string appendS(std::string_view word, uint64_t amount, bool uppercase = false);
            std::string versatile(std::string_view singular, std::string_view plural, uint64_t amount);
        };

#ifdef CW_GEODE_ID
        namespace internal {
            template <ConstexprString Prefix, char Sep, ConstexprString Lit>
            consteval auto join() {
                return ConstexprString<>::toLiteral([] {
                    ConstexprString<> s;
                    s.push(std::string_view{ Prefix.data(), Prefix.size() });

                    if constexpr (Sep != '\0') s.push(Sep);
                    s.push(std::string_view{ Lit.data(), Lit.size() });

                    return s;
                });
            }
        };
#endif
    };
};

#ifdef CW_GEODE_ID
template <geode::utils::string::ConstexprString Lit>
constexpr auto operator""_gode() {
    return cw::str::internal::join<CW_GEODE_ID, '/', Lit>();
}
#endif