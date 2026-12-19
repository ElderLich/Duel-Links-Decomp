#include "printed.hpp"

namespace steam_printed
{
extern "C" int hasKindClass18Attribute5(int cardID) noexcept
{
    return kindClass[6ull * ((printed(cardID).first >> 16) & 63)] == 18
        && (printed(cardID).first & 0x3c00000u) == 0x1400000u;
}
}
