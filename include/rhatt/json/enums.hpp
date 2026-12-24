#pragma once

#include "../ns.hpp"

#include "../base/concepts.hpp"

#include <matjson.hpp>

template <cw::Enum T>
struct cw::json::Serialize<T> {
    using U = std::underlying_type_t<T>;

    static geode::Result<T> fromJson(Value const& value) {
        GEODE_UNWRAP_INTO(U out, value.as<U>());
        return geode::Ok((T)out);
    }

    static Value toJson(T const& value) {
        return Value{ (U)value };
    }
};