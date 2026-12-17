#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow15874(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow15874, nullptr, row->mask, 0);
}
}
