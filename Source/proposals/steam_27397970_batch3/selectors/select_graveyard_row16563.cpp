#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow16563(const SelectionRow* row, int player, unsigned value) noexcept
{
    const unsigned capped = value < 12 ? value : 12;
    const unsigned mask = row->mask | ((capped | 32u) << 17);
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow16563, nullptr, mask, 8);
}
}
