#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow16490(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterHandRow16489, nullptr, row->mask, 0);
}
}
