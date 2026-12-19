#include "printed.hpp"

namespace steam_printed
{
extern "C" int hasKindClass10Attribute6(int cardID) noexcept
{
    return kindClass[6ull * ((printed(cardID).first >> 16) & 63)] == 10
        && (printed(cardID).first & 0x3c00000u) == 0x1800000u;
}
}
