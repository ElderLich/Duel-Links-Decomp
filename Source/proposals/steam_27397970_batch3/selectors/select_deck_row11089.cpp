#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow11089(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    filterBanishedRow10602, nullptr, row->mask, 0);
}
}
