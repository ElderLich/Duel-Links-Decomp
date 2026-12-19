#include "printed.hpp"

namespace steam_printed
{
extern "C" int hasKindClass3Attribute1(int cardID) noexcept
{
    return kindClass[6ull * ((printed(cardID).first >> 16) & 63)] == 3
        && (printed(cardID).first & 0x3c00000u) == 0x400000u;
}
}
