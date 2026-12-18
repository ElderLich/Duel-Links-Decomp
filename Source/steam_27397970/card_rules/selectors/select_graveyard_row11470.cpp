#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow11470(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow11470, nullptr, row->mask, 0x8000);
}
}
