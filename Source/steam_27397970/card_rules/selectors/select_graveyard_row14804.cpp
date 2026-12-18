#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow14804(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow14804, nullptr, row->mask, 0x2000);
}
}
