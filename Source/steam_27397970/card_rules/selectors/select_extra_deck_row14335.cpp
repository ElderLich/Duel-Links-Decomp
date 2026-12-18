#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow14335(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow14335, nullptr, row->mask, 0);
}
}
