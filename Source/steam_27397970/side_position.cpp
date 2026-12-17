#include "position_context.h"

extern "C" __declspec(dllexport) void setSideValue(PositionContext* context, int side, short value) noexcept
{
    context->sides[side & 1].value = value;
}

extern "C" __declspec(dllexport) int oppositePositionAtLeastSeven(const PositionContext* context) noexcept
{
    const unsigned int opposite = (~context->flags) & 1;
    return context->sides[opposite].position >= 7;
}
