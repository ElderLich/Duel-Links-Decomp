#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow18940(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow18940, nullptr, row->mask, 8);
}
}
