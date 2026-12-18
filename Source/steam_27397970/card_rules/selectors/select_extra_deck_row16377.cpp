#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow16377(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow16377, nullptr, row->mask, 2);
}
}
