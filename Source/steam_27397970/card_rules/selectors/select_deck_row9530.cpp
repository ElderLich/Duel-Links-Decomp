#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow9530(const SelectionRow* row, int, int selectedPlayer) noexcept
{
    const int mode = static_cast<int>(static_cast<unsigned>(row->parameter) << 25);
    return scanDeck(selectedPlayer, row->cardID, row->variant,
                    nullptr, nullptr, row->mask, mode);
}
}
