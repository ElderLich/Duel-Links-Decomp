#include "selectors.hpp"

namespace steam_selectors
{
extern "C" void selectGraveyardRow8222(const SelectionRow* row, int player, int) noexcept
{
    scanGraveyard(player, row->cardID, row->variant,
                  filterGraveyardRow6453, nullptr, row->mask, 1);
    effectState->activeEffect->cardID = 8222;
}
}
