#pragma once

#include "../ns.hpp"

#include "../base/concepts.hpp"

#include <matjson.hpp>

#include <asp/time/SystemTime.hpp>

#include <Geode/cocos/cocoa/CCGeometry.h>

namespace cw::json {
    using namespace matjson;
};

template <cw::Enum T>
struct cw::json::Serialize<T> {
    using U = std::underlying_type_t<T>;

    static geode::Result<T> fromJson(cw::json::Value const& value) {
        GEODE_UNWRAP_INTO(U out, value.as<U>());
        return geode::Ok((T)out);
    }

    static cw::json::Value toJson(T const& value) {
        return cw::json::Value{ (U)value };
    }
};

template <>
struct cw::json::Serialize<cocos2d::CCPoint> final {
    static geode::Result<cocos2d::CCPoint> fromJson(Value const& value);
    static cw::json::Value toJson(cocos2d::CCPoint const& value);
};

template <>
struct cw::json::Serialize<cocos2d::CCSize> final {
    static geode::Result<cocos2d::CCSize> fromJson(Value const& value);
    static cw::json::Value toJson(cocos2d::CCSize const& value);
};

template <>
struct cw::json::Serialize<asp::Duration> final {
    static geode::Result<asp::Duration> fromJson(Value const& value);
    static cw::json::Value toJson(asp::Duration const& value);
};

template <>
struct cw::json::Serialize<asp::SystemTime> final {
    static geode::Result<asp::SystemTime> fromJson(Value const& value);
    static cw::json::Value toJson(asp::SystemTime const& value);
};