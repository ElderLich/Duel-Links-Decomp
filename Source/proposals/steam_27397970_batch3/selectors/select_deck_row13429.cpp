#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow13429(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterHandRow14440, nullptr, row->mask, 4);
}
}
