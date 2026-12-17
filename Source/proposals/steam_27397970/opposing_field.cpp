#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int opposingField(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1072, 0, 0);
}
}
