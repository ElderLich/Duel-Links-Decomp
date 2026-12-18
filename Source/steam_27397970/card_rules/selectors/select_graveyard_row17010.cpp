#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow17010(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow17010, nullptr, row->mask, 0x10000);
}
}
