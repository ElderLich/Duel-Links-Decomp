#include "printed.hpp"

namespace steam_printed
{
extern "C" bool hasIcon2(int cardID) noexcept
{
    return (printed(cardID).second & 0x1c0000u) == 0x80000u;
}
}
