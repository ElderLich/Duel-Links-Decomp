#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow7508(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow7508, nullptr, row->mask, 0);
}
}
