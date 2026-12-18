#include "filters.hpp"

namespace steam_filters
{
extern "C" int scanGraveyardWithoutPredicate(const SelectionRow* row, int player) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, nullptr, nullptr, row->mask, 0x800);
}
}
