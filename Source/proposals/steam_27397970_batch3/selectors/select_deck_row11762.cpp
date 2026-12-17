#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow11762(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow11762, nullptr, row->mask, 0x100);
}
}
