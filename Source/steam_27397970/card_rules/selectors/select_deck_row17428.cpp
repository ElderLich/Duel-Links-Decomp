#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow17428(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow17428, nullptr, row->mask, 4);
}
}
