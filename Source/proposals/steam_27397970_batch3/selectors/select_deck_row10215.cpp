#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow10215(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow10215, nullptr, row->mask, 0);
}
}
