#include <rhatt/ui/layout.hpp>

#include <rhatt/prelude.h>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace cw;

SimpleAxisLayout* layout::create(Axis axis, float gap, bool reverse) {
    return SimpleAxisLayout::create(axis)
        ->setGap(gap)
        ->setMainAxisScaling(AxisScaling::Fit)
        ->setCrossAxisScaling(AxisScaling::Fit)
        ->setMainAxisDirection(reverse ? AxisDirection::BackToFront : AxisDirection::FrontToBack)
        ->setMinRelativeScale(std::nullopt)
        ->setMaxRelativeScale(1.0f);
}

SimpleAxisLayout* layout::createRow(float gap, bool reverse) {
    return create(Axis::Row, gap, reverse);
}

SimpleAxisLayout* layout::createColumn(float gap, bool reverse) {
    return create(Axis::Column, gap, reverse);
}