#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow16397(const SelectionRow* row, int player, int) noexcept
{
    const int mode = row->cardID == 17111 ? 0 : 4;
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow16397, nullptr, row->mask, mode);
}
}
