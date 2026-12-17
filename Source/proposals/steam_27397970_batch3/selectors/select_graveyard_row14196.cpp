#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow14196(const SelectionRow* row, int player, unsigned short choice) noexcept
{
    const auto predicate = choice ? nullptr : filterGraveyardRow14196;
    return scanGraveyard(player, row->cardID, row->variant,
                         predicate, nullptr, row->mask, 0x1000);
}
}
