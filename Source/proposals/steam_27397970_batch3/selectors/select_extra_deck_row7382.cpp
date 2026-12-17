#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow7382(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow7382, nullptr, row->mask, 0);
}
}
