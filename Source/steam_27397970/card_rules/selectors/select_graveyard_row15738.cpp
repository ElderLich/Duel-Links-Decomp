#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow15738(const SelectionRow* row, int player, unsigned short choice) noexcept
{
    unsigned mask = row->mask;
    if (choice == 1)
        mask &= ~12u;
    else if (choice == 7)
        mask &= ~10u;
    else if (choice == 8)
        mask &= ~6u;
    return scanGraveyard(player, row->cardID, row->variant,
                         filterBanishedRow10602, nullptr, mask, 0);
}
}
