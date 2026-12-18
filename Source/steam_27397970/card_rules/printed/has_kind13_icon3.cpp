#include "printed.hpp"

namespace steam_printed
{
extern "C" int hasKind13Icon3(int cardID) noexcept
{
    return (printed(cardID).first & 0x3f0000u) == 0xd0000u
        && (printed(cardID).second & 0x1c0000u) == 0xc0000u;
}
}
