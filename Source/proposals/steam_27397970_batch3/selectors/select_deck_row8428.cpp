#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow8428(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow8428, nullptr, row->mask, 0);
}
}
