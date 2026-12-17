#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow21465(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow21465, nullptr, row->mask, 0);
}
}
