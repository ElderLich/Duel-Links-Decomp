#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow16482(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow16482, nullptr, row->mask, 0);
}
}
