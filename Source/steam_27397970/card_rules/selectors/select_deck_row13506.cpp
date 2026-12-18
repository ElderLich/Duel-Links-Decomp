#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow13506(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow13506, nullptr, row->mask, 0x100);
}
}
