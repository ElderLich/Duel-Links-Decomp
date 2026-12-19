#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow10958(const SelectionRow* row, int player, unsigned short value) noexcept
{
    const unsigned flags = value & ~0xfbu;
    const unsigned low = static_cast<unsigned char>(value);
    const unsigned mask = row->mask | 0x900u | ((flags | (low << 17)) << 9);
    return scanExtraDeck(player, row->cardID, row->variant,
                         nullptr, nullptr, mask, 2);
}
}
