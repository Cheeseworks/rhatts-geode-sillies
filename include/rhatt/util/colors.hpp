#pragma once

#include "../ns.hpp"

#include <algorithm>

#include <Geode/cocos/include/ccTypes.h>

namespace cw {
    namespace colors {
        inline constexpr cocos2d::ccColor3B white{ 255, 255, 255 };
        inline constexpr cocos2d::ccColor3B gray{ 150, 150, 150 };
        inline constexpr cocos2d::ccColor3B red{ 225, 75, 100 };
        inline constexpr cocos2d::ccColor3B yellow{ 250, 250, 25 };
        inline constexpr cocos2d::ccColor3B green{ 100, 255, 100 };
        inline constexpr cocos2d::ccColor3B cyan{ 10, 175, 255 };
        inline constexpr cocos2d::ccColor3B blue{ 0, 120, 255 };
        inline constexpr cocos2d::ccColor3B pink{ 235, 90, 160 };
        inline constexpr cocos2d::ccColor3B purple{ 105, 25, 200 };
        inline constexpr cocos2d::ccColor3B gold{ 255, 200, 150 };
        inline constexpr cocos2d::ccColor3B black{ 25, 25, 25 };
        inline constexpr cocos2d::ccColor3B orange{ 255, 165, 0 };
        inline constexpr cocos2d::ccColor3B lime{ 50, 205, 50 };
        inline constexpr cocos2d::ccColor3B teal{ 0, 130, 130 };
        inline constexpr cocos2d::ccColor3B magenta{ 255, 0, 255 };
        inline constexpr cocos2d::ccColor3B indigo{ 75, 0, 130 };
        inline constexpr cocos2d::ccColor3B violet{ 240, 130, 240 };
        inline constexpr cocos2d::ccColor3B maroon{ 130, 0, 0 };
        inline constexpr cocos2d::ccColor3B navy{ 0, 0, 130 };
        inline constexpr cocos2d::ccColor3B olive{ 130, 130, 0 };
        inline constexpr cocos2d::ccColor3B brown{ 165, 40, 40 };
        inline constexpr cocos2d::ccColor3B silver{ 190, 190, 190 };
        inline constexpr cocos2d::ccColor3B lightGray{ 210, 210, 210 };
        inline constexpr cocos2d::ccColor3B darkGray{ 75, 75, 75 };
        inline constexpr cocos2d::ccColor3B charcoal{ 45, 45, 45 };
        inline constexpr cocos2d::ccColor3B slate{ 110, 125, 140 };
        inline constexpr cocos2d::ccColor3B cream{ 255, 250, 220 };
        inline constexpr cocos2d::ccColor3B beige{ 245, 225, 190 };
        inline constexpr cocos2d::ccColor3B crimson{ 220, 20, 60 };
        inline constexpr cocos2d::ccColor3B coral{ 255, 125, 105 };
        inline constexpr cocos2d::ccColor3B salmon{ 250, 125, 115 };
        inline constexpr cocos2d::ccColor3B rose{ 255, 100, 150 };
        inline constexpr cocos2d::ccColor3B amber{ 255, 190, 0 };
        inline constexpr cocos2d::ccColor3B chartreuse{ 125, 255, 0 };
        inline constexpr cocos2d::ccColor3B emerald{ 80, 200, 120 };
        inline constexpr cocos2d::ccColor3B forest{ 35, 140, 75 };
        inline constexpr cocos2d::ccColor3B mint{ 170, 255, 215 };
        inline constexpr cocos2d::ccColor3B turquoise{ 65, 220, 210 };
        inline constexpr cocos2d::ccColor3B aqua{ 0, 255, 255 };
        inline constexpr cocos2d::ccColor3B sky{ 130, 205, 255 };
        inline constexpr cocos2d::ccColor3B azure{ 0, 125, 255 };
        inline constexpr cocos2d::ccColor3B cobalt{ 20, 70, 180 };
        inline constexpr cocos2d::ccColor3B lavender{ 230, 230, 250 };
        inline constexpr cocos2d::ccColor3B orchid{ 220, 130, 215 };
        inline constexpr cocos2d::ccColor3B plum{ 145, 50, 145 };
        inline constexpr cocos2d::ccColor3B darkRed{ 130, 35, 50 };
        inline constexpr cocos2d::ccColor3B darkYellow{ 145, 145, 15 };
        inline constexpr cocos2d::ccColor3B darkGreen{ 45, 130, 45 };
        inline constexpr cocos2d::ccColor3B darkCyan{ 0, 95, 130 };
        inline constexpr cocos2d::ccColor3B darkBlue{ 15, 55, 145 };
        inline constexpr cocos2d::ccColor3B darkPink{ 145, 35, 95 };
        inline constexpr cocos2d::ccColor3B darkPurple{ 65, 15, 115 };
        inline constexpr cocos2d::ccColor3B darkGold{ 155, 115, 75 };
        inline constexpr cocos2d::ccColor3B darkOrange{ 175, 85, 0 };
        inline constexpr cocos2d::ccColor3B darkLime{ 60, 125, 30 };
        inline constexpr cocos2d::ccColor3B darkTeal{ 0, 75, 75 };
        inline constexpr cocos2d::ccColor3B darkMagenta{ 135, 0, 135 };
        inline constexpr cocos2d::ccColor3B darkIndigo{ 45, 0, 75 };
        inline constexpr cocos2d::ccColor3B darkViolet{ 115, 50, 145 };
        inline constexpr cocos2d::ccColor3B darkMaroon{ 85, 0, 0 };
        inline constexpr cocos2d::ccColor3B darkNavy{ 0, 0, 85 };
        inline constexpr cocos2d::ccColor3B darkOlive{ 75, 75, 0 };
        inline constexpr cocos2d::ccColor3B darkBrown{ 95, 25, 25 };
        inline constexpr cocos2d::ccColor3B darkCrimson{ 125, 10, 35 };
        inline constexpr cocos2d::ccColor3B darkCoral{ 170, 65, 50 };
        inline constexpr cocos2d::ccColor3B darkRose{ 155, 45, 85 };
        inline constexpr cocos2d::ccColor3B darkAmber{ 155, 105, 0 };
        inline constexpr cocos2d::ccColor3B darkEmerald{ 35, 115, 65 };
        inline constexpr cocos2d::ccColor3B darkForest{ 20, 75, 40 };
        inline constexpr cocos2d::ccColor3B darkTurquoise{ 25, 120, 115 };
        inline constexpr cocos2d::ccColor3B darkAqua{ 0, 130, 130 };
        inline constexpr cocos2d::ccColor3B darkSky{ 55, 115, 155 };
        inline constexpr cocos2d::ccColor3B darkAzure{ 0, 70, 145 };
        inline constexpr cocos2d::ccColor3B darkCobalt{ 10, 35, 100 };
        inline constexpr cocos2d::ccColor3B darkLavender{ 125, 125, 165 };
        inline constexpr cocos2d::ccColor3B darkOrchid{ 125, 65, 120 };
        inline constexpr cocos2d::ccColor3B darkPlum{ 75, 25, 75 };

        namespace internal {
            inline constexpr cocos2d::ccColor3B lerpColor(cocos2d::ccColor3B const& a, cocos2d::ccColor3B const& b, float t) noexcept {
                return {
                    static_cast<GLubyte>(a.r + (b.r - a.r) * t),
                    static_cast<GLubyte>(a.g + (b.g - a.g) * t),
                    static_cast<GLubyte>(a.b + (b.b - a.b) * t),
                };
            }
        };

        inline constexpr cocos2d::ccColor3B fadeColor(float value) noexcept {
            value = std::clamp(value, 0.0f, 100.0f);

            if (value <= 50.0f) {
                auto t = value / 50.0f;
                return internal::lerpColor(red, yellow, t);
            } else {
                auto t = (value - 50.0f) / 50.0f;
                return internal::lerpColor(yellow, green, t);
            };
        }
    };
};