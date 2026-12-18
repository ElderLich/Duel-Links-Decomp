#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow10958(const SelectionRow* row, int player, unsigned short value) noexcept
{
    const unsigned flags = value & 0xff04u;
    const unsigned mask = row->mask | 0x900u | (flags << 9) | (static_cast<unsigned>(value) << 26);
    return scanExtraDeck(player, row->cardID, row->variant,
                         nullptr, nullptr, mask, 2);
}
}
