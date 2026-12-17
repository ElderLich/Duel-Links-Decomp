#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow14416(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow14416, nullptr, row->mask, 0);
}
}
