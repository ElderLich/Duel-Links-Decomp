#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow15738(const SelectionRow* row, int player, int choice) noexcept
{
    const auto kind = static_cast<unsigned short>(choice);
    unsigned mask = row->mask;
    if (kind == 1)
        mask &= ~12u;
    if (kind == 7)
        mask &= ~10u;
    if (kind == 8)
        mask &= ~6u;
    return scanGraveyard(player, row->cardID, row->variant,
                         filterBanishedRow10602, nullptr, mask, 0);
}
}
