#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow17825(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow17825, nullptr, row->mask, 0x80);
}
}
