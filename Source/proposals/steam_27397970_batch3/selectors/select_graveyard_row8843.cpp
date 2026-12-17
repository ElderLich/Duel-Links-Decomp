#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow8843(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow8843, nullptr, row->mask, 8);
}
}
