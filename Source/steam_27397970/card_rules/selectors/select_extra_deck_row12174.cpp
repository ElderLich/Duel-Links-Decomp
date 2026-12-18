#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow12174(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow12174, nullptr, row->mask, 0);
}
}
