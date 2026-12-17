#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow13872(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow13872, nullptr, row->mask, 0);
}
}
