#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow21593(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow21593, nullptr, row->mask, 4);
}
}
