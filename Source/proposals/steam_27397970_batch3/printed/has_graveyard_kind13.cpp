#include "printed.hpp"

namespace steam_printed
{
extern "C" bool hasGraveyardKind13(int side, int slot) noexcept
{
    return (printed(listedID(side, slot, graveyardCards)).first & 0x3f0000u) == 0xd0000u;
}
}
