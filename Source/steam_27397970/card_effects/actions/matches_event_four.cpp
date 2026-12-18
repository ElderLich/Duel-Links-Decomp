#include "actions.hpp"

namespace steam_actions
{
extern "C" int matchesEventFour(const Effect* effect) noexcept
{
    return effect->event == 4;
}
}
