#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow16012(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow16012, nullptr, row->mask, 0);
}
}
