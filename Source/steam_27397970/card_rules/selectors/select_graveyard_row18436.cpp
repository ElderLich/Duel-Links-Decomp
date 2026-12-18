#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow18436(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow18436, nullptr, row->mask, 0);
}
}
