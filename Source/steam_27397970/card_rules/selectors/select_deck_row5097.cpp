#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow5097(const SelectionRow* row, int player, int) noexcept
{
    const auto predicate = (row->mask & 0xe0u) == 0x60u ? filterDeckRow5097Alternate : filterHandRow20233;
    return scanDeck(player, row->cardID, row->variant,
                    predicate, nullptr, row->mask, 0x80);
}
}
