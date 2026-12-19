#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow13438(const SelectionRow* row, int player, int selectedPlayer) noexcept
{
    const int mode = player != selectedPlayer ? 69 : 12;
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow13438, nullptr, row->mask, mode);
}
}
