#include "printed.hpp"

namespace steam_printed
{
extern "C" bool hasRace22(int cardID) noexcept
{
    return (printed(cardID).second & 0x7e00000u) == 0x2c00000u;
}
}
