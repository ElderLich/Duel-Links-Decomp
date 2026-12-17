#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow22442(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow22442, nullptr, row->mask, 1);
}
}
