#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow23551(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow23551, nullptr, row->mask, 0);
}
}
