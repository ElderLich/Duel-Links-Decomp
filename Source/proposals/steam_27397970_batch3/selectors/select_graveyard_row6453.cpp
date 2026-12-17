#include "selectors.hpp"

namespace steam_selectors
{
extern "C" void selectGraveyardRow6453(const SelectionRow* row, int player, int) noexcept
{
    scanGraveyard(player, row->cardID, row->variant,
                  filterGraveyardRow6453, nullptr, row->mask, 0x1000);
    effectState->activeEffect->cardID = row->cardID;
}
}
