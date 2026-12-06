#pragma once

#include "../ns.hpp"

#include <Geode/ui/Button.hpp>

namespace cw {
    struct LinkButton final {
        std::string id;
        std::string sprite;
        geode::Button::ButtonCallback callback;
    };
};