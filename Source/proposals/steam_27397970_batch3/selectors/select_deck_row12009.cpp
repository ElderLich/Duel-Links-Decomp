#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow12009(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow12009, nullptr, row->mask, 0);
}
}
