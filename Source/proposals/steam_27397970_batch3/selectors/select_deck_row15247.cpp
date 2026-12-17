#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow15247(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow15247, nullptr, row->mask, 0);
}
}
