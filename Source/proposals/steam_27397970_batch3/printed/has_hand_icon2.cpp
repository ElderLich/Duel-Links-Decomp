#include "printed.hpp"

namespace steam_printed
{
extern "C" bool hasHandIcon2(int side, int slot) noexcept
{
    return (printed(listedID(side, slot, handCards)).second & 0x1c0000u) == 0x80000u;
}
}
