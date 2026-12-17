#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow16541(const SelectionRow* row, int player, unsigned short value) noexcept
{
    const unsigned mask = row->mask | (static_cast<unsigned>(value) << 26);
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow16541, nullptr, mask, 0);
}
}
