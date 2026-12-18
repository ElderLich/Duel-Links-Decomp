#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow8988(const SelectionRow* row, int player, int) noexcept
{
    const unsigned mask = row->mask | 0x700u;
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow8988, nullptr, mask, 0x100);
}
}
