#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow12767(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow12767, nullptr, row->mask, 0);
}
}
