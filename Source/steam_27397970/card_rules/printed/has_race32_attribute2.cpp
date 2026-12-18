#include "printed.hpp"

namespace steam_printed
{
extern "C" int hasRace32Attribute2(int cardID) noexcept
{
    return (printed(cardID).second & 0x7e00000u) == 0x4000000u
        && (printed(cardID).first & 0x3c00000u) == 0x800000u;
}
}
