#include "printed.hpp"

namespace steam_printed
{
extern "C" int hasAttribute1Race15(int cardID) noexcept
{
    return (printed(cardID).first & 0x3c00000u) == 0x400000u
        && (printed(cardID).second & 0x7e00000u) == 0x1e00000u;
}
}
