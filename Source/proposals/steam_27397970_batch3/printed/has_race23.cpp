#include "printed.hpp"

namespace steam_printed
{
extern "C" bool hasRace23(int cardID) noexcept
{
    return (printed(cardID).second & 0x7e00000u) == 0x2e00000u;
}
}
