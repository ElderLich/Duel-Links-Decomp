#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow13554(const SelectionRow* row, int player, unsigned short value) noexcept
{
    const unsigned mask = row->mask | (static_cast<unsigned>(value) << 26);
    return scanDeck(player, row->cardID, row->variant,
                    nullptr, nullptr, mask, 4);
}
}
