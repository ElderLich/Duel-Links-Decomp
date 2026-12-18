#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow12272(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterHandRow12477, nullptr, row->mask, 0x1000);
}
}
