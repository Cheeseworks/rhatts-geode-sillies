#pragma once

#include <Geode/ui/SimpleAxisLayout.hpp>

namespace cw::ui::layout {
    geode::SimpleAxisLayout* createRow(float gap = 5.0f, bool reverse = false);
    geode::SimpleAxisLayout* createColumn(float gap = 5.0f, bool reverse = false);

    geode::SimpleAxisLayout* create(geode::Axis axis, float gap = 5.0f, bool reverse = false);
};