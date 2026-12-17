#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow18213(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow18213, nullptr, row->mask, 0x100);
}
}
