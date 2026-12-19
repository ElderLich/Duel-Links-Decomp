#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow16397(const SelectionRow* row, int player, int) noexcept
{
    const int mode = static_cast<short>(row->cardID) != 17111 ? 4 : 0;
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow16397, nullptr, row->mask, mode);
}
}
