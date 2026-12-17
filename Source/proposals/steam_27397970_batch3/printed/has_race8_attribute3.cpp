#include "printed.hpp"

namespace steam_printed
{
extern "C" int hasRace8Attribute3(int cardID) noexcept
{
    return (printed(cardID).second & 0x7e00000u) == 0x1000000u
        && (printed(cardID).first & 0x3c00000u) == 0xc00000u;
}
}
