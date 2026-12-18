#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow4962(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow4962, nullptr, row->mask, 0);
}
}
