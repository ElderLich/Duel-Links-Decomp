#include "printed.hpp"

namespace steam_printed
{
extern "C" int hasRace1(int cardID) noexcept
{
    return (printed(cardID).second & 0x7e00000u) == 0x200000u;
}
}
