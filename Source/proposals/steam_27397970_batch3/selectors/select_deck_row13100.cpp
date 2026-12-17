#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow13100(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow13100, nullptr, row->mask, 0);
}
}
