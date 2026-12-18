#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow11452(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow11452, nullptr, row->mask, 0);
}
}
