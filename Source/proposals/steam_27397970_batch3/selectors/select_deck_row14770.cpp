#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow14770(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow14770, nullptr, row->mask, 0);
}
}
