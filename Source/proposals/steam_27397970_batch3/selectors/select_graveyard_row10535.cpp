#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow10535(const SelectionRow* row, int player, int selectedPlayer) noexcept
{
    const int mode = player == selectedPlayer ? 0 : 1;
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow10535, nullptr, row->mask, mode);
}
}
