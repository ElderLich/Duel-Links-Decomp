#include "printed.hpp"

namespace steam_printed
{
extern "C" bool hasGraveyardIcon3(int side, int slot) noexcept
{
    return (printed(listedID(side, slot, graveyardCards)).second & 0x1c0000u) == 0xc0000u;
}
}
