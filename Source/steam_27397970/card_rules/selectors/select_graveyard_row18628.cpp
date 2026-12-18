#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow18628(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow18628, nullptr, row->mask, 8);
}
}
