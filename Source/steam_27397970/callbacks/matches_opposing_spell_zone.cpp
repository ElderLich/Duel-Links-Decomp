#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int matchesOpposingSpellZone(const Effect* effect, int player, int position) noexcept
{
    // The shared filter also handles the Field Zone and a reversed side.
    constexpr unsigned opposingSpellTrapOrField = 0x1842u;
    return testField(effect, player, position, opposingSpellTrapOrField, 0, 0);
}
}
