#include "printed.hpp"

namespace steam_printed
{
extern "C" int hasKindClass12Attribute2(int cardID) noexcept
{
    return kindClass[6ull * ((printed(cardID).first >> 16) & 63)] == 12
        && (printed(cardID).first & 0x3c00000u) == 0x800000u;
}
}
