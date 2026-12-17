#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow20461(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterHandRow7382, nullptr, row->mask, 0);
}
}
