#include "printed.hpp"

namespace steam_printed
{
extern "C" int hasKindClass12Attribute3(int cardID) noexcept
{
    return kindClass[6ull * ((printed(cardID).first >> 16) & 63)] == 12
        && (printed(cardID).first & 0x3c00000u) == 0xc00000u;
}
}
