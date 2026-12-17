#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow12337(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow12337, nullptr, row->mask, 0);
}
}
