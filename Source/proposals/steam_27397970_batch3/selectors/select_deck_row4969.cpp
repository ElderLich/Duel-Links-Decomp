#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow4969(const SelectionRow* row, int player, unsigned short value) noexcept
{
    const int mode = static_cast<int>((static_cast<unsigned>(value) << 25) | 0x8u);
    return scanDeck(player, row->cardID, row->variant,
                    nullptr, nullptr, row->mask, mode);
}
}
