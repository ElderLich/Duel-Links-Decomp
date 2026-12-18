#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow7419(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow7419, nullptr, row->mask, 0x1000);
}
}
