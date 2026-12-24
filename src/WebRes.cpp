#include <rhatt/util/WebRes.hpp>

#include <Geode/loader/Mod.hpp>

using namespace geode::prelude;
using namespace cw;

Result<WebRes> json::Serialize<WebRes>::fromJson(json::Value const& value) {
    GEODE_UNWRAP_INTO(std::string error, value["error"].asString());

    uint16_t code = 200;
    GEODE_UNWRAP_INTO_IF_OK(code, value["code"].asUInt());

    return Ok(WebRes(value["payload"], std::move(error), code));
}

json::Value json::Serialize<WebRes>::toJson(WebRes const& value) {
    json::Value obj;

    obj["payload"] = value.getPayloadValue();
    obj["error"] = value.getError();
    obj["code"] = value.getCode();

    return obj;
}

struct WebRes::Impl final {
    json::Value payload;
    std::string error;

    uint16_t code = 200;
};

WebRes::WebRes(json::Value payload, std::string error, uint16_t code) : m_impl(std::make_unique<Impl>(std::move(payload), std::move(error), code)) {}
WebRes::~WebRes() = default;

WebRes request::parse(web::WebResponse const& res) {
    auto const fallback = [&res](std::string err) {
        log::error("Failed to process web response: {}", err);
        return WebRes(std::nullptr_t(), std::move(err), res.code());
    };

    auto jsonRes = res.json();
    if (jsonRes.isErr()) return fallback(std::move(jsonRes).unwrapErr());

    auto json = std::move(jsonRes).unwrap();
    if (!json.contains("code") || !json["code"].isNumber()) json["code"] = res.code();

    auto resp = std::move(json).as<WebRes>();
    if (resp.isErr()) return fallback(std::move(resp).unwrapErr());

    return std::move(resp).unwrap();
}

web::WebRequest request::base() {
    auto mod = Mod::get();
    auto loader = Loader::get();

    return web::WebRequest()
        .userAgent(
            fmt::format(
                "{}/{} ({}, Geode {}, GD {})",
                str::remove(mod->getName(), " "),
                mod->getVersion().toVString(false),
                platform::getString(),
                loader->getVersion(),
                loader->getGameVersion()
            )
        )
        .timeout(asp::Duration::fromSecs(15));
}

web::WebRequest request::setBytes(geode::utils::web::WebRequest other, ByteVector data) {
    return other.body(std::move(data));
}

json::Value& WebRes::getPayloadValue() & noexcept {
    return m_impl->payload;
}

json::Value&& WebRes::getPayloadValue() && noexcept {
    return std::move(m_impl->payload);
}

json::Value const& WebRes::getPayloadValue() const& noexcept {
    return m_impl->payload;
}

ZStringView WebRes::getError() const noexcept {
    return m_impl->error;
}

uint16_t WebRes::getCode() const noexcept {
    return m_impl->code;
}

bool WebRes::isOk() const noexcept {
    return !m_impl->payload.isNull() && m_impl->error.empty();
}

bool WebRes::isErr() const noexcept {
    return m_impl->payload.isNull() || m_impl->code >= 400 || !m_impl->error.empty();
}