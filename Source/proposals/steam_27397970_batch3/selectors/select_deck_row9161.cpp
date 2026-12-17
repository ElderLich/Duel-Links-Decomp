#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow9161(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow9161, nullptr, row->mask, 0x6000000);
}
}
