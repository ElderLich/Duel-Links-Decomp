#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesFaceUpCard24407(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1814, 0, 0)
        && sameCardIdentity(fieldCardID(player, position), 24407);
}
}
