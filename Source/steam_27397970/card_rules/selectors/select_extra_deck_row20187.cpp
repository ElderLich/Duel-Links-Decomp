#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow20187(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow20187, nullptr, row->mask, 0);
}
}
