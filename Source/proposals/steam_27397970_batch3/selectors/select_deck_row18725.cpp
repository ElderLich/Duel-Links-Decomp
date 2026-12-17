#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow18725(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow18725, nullptr, row->mask, 0);
}
}
