#pragma once

#include "../ns.hpp"

#include <matjson.hpp>

#include <asp/time/SystemTime.hpp>

template <>
struct cw::json::Serialize<asp::Duration> final {
    static geode::Result<asp::Duration> fromJson(Value const& value);
    static Value toJson(asp::Duration const& value);
};

template <>
struct cw::json::Serialize<asp::SystemTime> final {
    static geode::Result<asp::SystemTime> fromJson(Value const& value);
    static Value toJson(asp::SystemTime const& value);
};