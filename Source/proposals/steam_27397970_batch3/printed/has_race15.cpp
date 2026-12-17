#include "printed.hpp"

namespace steam_printed
{
extern "C" bool hasRace15(int cardID) noexcept
{
    return (printed(cardID).second & 0x7e00000u) == 0x1e00000u;
}
}
