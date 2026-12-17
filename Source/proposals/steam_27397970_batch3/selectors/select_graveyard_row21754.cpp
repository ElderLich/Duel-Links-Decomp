#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow21754(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         nullptr, nullptr, row->mask, 0x801);
}
}
