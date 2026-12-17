#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow16621(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow16621, nullptr, row->mask, 0);
}
}
