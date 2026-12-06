#include <rhatt/util/serializer.hpp>

#include <rhatt/prelude.h>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace cw;

Result<CCPoint> cw::json::Serialize<CCPoint>::fromJson(Value const& value) {
    CCPoint out;

    GEODE_UNWRAP_INTO(out.x, value["x"].asFloat());
    GEODE_UNWRAP_INTO(out.y, value["y"].asFloat());

    return Ok(out);
}

cw::json::Value cw::json::Serialize<CCPoint>::toJson(CCPoint const& value) {
    Value out;
    out["x"] = value.x;
    out["y"] = value.y;

    return out;
}

Result<CCSize> cw::json::Serialize<CCSize>::fromJson(Value const& value) {
    CCSize out;

    GEODE_UNWRAP_INTO(out.width, value["width"].asFloat());
    GEODE_UNWRAP_INTO(out.height, value["height"].asFloat());

    return Ok(out);
}

cw::json::Value cw::json::Serialize<CCSize>::toJson(CCSize const& value) {
    Value out;
    out["width"] = value.width;
    out["height"] = value.height;

    return out;
}

Result<asp::SystemTime> cw::json::Serialize<asp::SystemTime>::fromJson(Value const& value) {
    asp::SystemTime out;

    GEODE_UNWRAP_INTO(auto _utime, value.asUInt());
    out = asp::SystemTime::fromUnix(_utime);

    return Ok(out);
}

cw::json::Value cw::json::Serialize<asp::SystemTime>::toJson(asp::SystemTime const& value) {
    return Value{ value.elapsed().seconds() };
}