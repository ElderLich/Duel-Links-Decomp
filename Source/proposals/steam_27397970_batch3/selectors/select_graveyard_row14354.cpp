#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow14354(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterBanishedRow10602, nullptr, row->mask, 1);
}
}
