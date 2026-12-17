#include "printed.hpp"

namespace steam_printed
{
extern "C" int hasKindFlag2Attribute6(int cardID) noexcept
{
    return kindFlag[6 * ((printed(cardID).first >> 16) & 63)] == 2
        && (printed(cardID).first & 0x3c00000u) == 0x1800000u;
}
}
