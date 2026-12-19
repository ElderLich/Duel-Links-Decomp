#include "printed.hpp"

namespace steam_printed
{
extern "C" int hasDeckAttribute6(int side, int slot) noexcept
{
    return (printed(listedID(side, slot, deckCards)).first & 0x3c00000u) == 0x1800000u;
}
}
