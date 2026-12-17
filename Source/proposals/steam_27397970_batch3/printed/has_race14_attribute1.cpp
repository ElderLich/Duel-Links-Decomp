#include "printed.hpp"

namespace steam_printed
{
extern "C" int hasRace14Attribute1(int cardID) noexcept
{
    return (printed(cardID).second & 0x7e00000u) == 0x1c00000u
        && (printed(cardID).first & 0x3c00000u) == 0x400000u;
}
}
