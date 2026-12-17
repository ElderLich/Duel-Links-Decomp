#include "actions.hpp"

namespace steam_actions
{
extern "C" int requestModeSixteen(Effect* effect) noexcept
{
    queueModeSixteen(effect);
    return 0;
}
}
