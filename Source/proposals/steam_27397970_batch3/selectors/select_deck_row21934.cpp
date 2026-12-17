#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow21934(const SelectionRow* row, int player, unsigned char value) noexcept
{
    const int mode = static_cast<int>((static_cast<unsigned>(value) << 25) | 0x5u);
    return scanDeck(player, row->cardID, row->variant,
                    row->predicate, nullptr, row->mask, mode);
}
}
