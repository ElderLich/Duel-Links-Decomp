#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow12250(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow12250, nullptr, row->mask, 4);
}
}
