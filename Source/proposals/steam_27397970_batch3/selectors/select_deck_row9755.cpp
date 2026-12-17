#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow9755(SelectionRow* row, int player, int) noexcept
{
    // The rule receives the same mask storage through its signed counterpart.
    int* parameter = reinterpret_cast<int*>(&row->mask);
    return scanDeck(player, row->cardID, row->variant,
                    filterDeckRow9755, parameter, row->mask, 4);
}
}
