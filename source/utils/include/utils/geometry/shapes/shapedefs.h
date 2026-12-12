#pragma once

#include <utils/numeric.h>

namespace puma
{
    enum class ShapeType
    {
        Chain,
        Circle,
        Polygon,
    };

    constexpr u32 kMaxVerticesPerShape = 8;
}