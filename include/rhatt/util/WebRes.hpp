#pragma once

#include "../ns.hpp"

#include "../Macros.h"

#include "../util.hpp"

#include "strings.hpp"
#include "serializer.hpp"

#include <Geode/utils/web.hpp>

namespace cw {
    namespace web = geode::utils::web;

    namespace url {
        static constexpr auto apiBase = CW_WEB_BASEURL;

        inline std::string apiEndpoint(std::string_view path = "") {
            return fmt::format("{}/api{}", apiBase, path);
        }
    };

    struct WebRes final {
    private:
        struct Impl;
        std::shared_ptr<Impl> m_impl;

    public:
        WebRes(json::Value payload = std::nullptr_t(), std::string error = "", uint16_t code = 200);
        ~WebRes();

        template <typename T>
        geode::Result<T> getPayload() const {
            return getPayloadValue().as<T>();
        }

        json::Value& getPayloadValue() & noexcept;
        json::Value&& getPayloadValue() && noexcept;
        json::Value const& getPayloadValue() const& noexcept;

        geode::ZStringView getError() const noexcept;
        uint16_t getCode() const noexcept;

        bool isOk() const noexcept;
        bool isErr() const noexcept;
    };

    namespace request {
        WebRes parse(web::WebResponse const& res);

        web::WebRequest base();

        geode::utils::web::WebRequest setBytes(geode::utils::web::WebRequest other, geode::ByteVector data);
    };
};

template <geode::utils::string::ConstexprString Lit>
constexpr auto operator""_url() {
    return cw::str::internal::join<cw::url::apiBase, '\0', Lit>();
}

template <geode::utils::string::ConstexprString Lit>
constexpr auto operator""_api() {
    return cw::str::internal::join<CW_WEB_BASEURL "/api", '\0', Lit>();
}

template <>
struct cw::json::Serialize<cw::WebRes> final {
    static geode::Result<cw::WebRes> fromJson(cw::json::Value const& value);
    static cw::json::Value toJson(cw::WebRes const& value);
};