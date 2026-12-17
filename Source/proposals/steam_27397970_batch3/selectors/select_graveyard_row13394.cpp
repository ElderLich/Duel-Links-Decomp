#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow13394(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterHandRow14440, nullptr, row->mask, 8);
}
}
