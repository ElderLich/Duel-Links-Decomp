#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow12093(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow11759, nullptr, row->mask, 4);
}
}
