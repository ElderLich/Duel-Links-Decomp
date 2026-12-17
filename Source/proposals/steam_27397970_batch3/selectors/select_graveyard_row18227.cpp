#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow18227(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow18227, nullptr, row->mask, 0);
}
}
