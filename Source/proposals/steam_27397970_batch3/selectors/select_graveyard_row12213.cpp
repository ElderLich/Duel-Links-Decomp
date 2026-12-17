#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow12213(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow12213, nullptr, row->mask, 8);
}
}
