#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow17385(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterDeckRow18481, nullptr, row->mask, 0);
}
}
