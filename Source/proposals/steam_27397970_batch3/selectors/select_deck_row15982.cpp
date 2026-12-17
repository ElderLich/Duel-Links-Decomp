#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow15982(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow15982, nullptr, row->mask, 0);
}
}
