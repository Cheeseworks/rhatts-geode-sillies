#pragma once

#include <asp/fs.hpp>

#include <Geode/cocos/cocoa/CCGeometry.h>

#include <Geode/binding/FMODAudioEngine.hpp>

namespace cw {

    namespace sfx {
        inline void play(geode::ZStringView file) {
            (void)FMODAudioEngine::sharedEngine()->playEffectAsync(file);
        }
    };

    namespace anchor {
        inline constexpr cocos2d::CCPoint center = { 0.5f, 0.5f };
    };

    namespace fs = asp::fs;
};