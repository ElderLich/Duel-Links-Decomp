#include "printed.hpp"

namespace steam_printed
{
extern "C" bool hasDeckRace10(int side, int slot) noexcept
{
    return (printed(listedID(side, slot, deckCards)).second & 0x7e00000u) == 0x1400000u;
}
}
