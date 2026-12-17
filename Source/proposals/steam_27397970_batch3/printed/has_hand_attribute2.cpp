#include "printed.hpp"

namespace steam_printed
{
extern "C" bool hasHandAttribute2(int side, int slot) noexcept
{
    return (printed(listedID(side, slot, handCards)).first & 0x3c00000u) == 0x800000u;
}
}
