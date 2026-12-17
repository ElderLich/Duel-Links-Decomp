#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow10992(const SelectionRow* row, int player, int) noexcept
{
    return scanDeck(player, row->cardID, row->variant,
                    nullptr, nullptr, row->mask, 0x204);
}
}
